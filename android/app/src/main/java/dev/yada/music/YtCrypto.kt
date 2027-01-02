package dev.yada.music

import android.content.Context
import android.security.keystore.KeyGenParameterSpec
import android.security.keystore.KeyProperties
import java.io.File
import java.security.KeyStore
import java.security.MessageDigest
import javax.crypto.Cipher
import javax.crypto.KeyGenerator
import javax.crypto.SecretKey
import javax.crypto.spec.GCMParameterSpec

// Native Android replacement for Windows DPAPI vault + Rust sha1 crate.
internal object YtCrypto {
    private val authSchemes = listOf(
        "SAPISIDHASH" to "SAPISID",
        "SAPISID1PHASH" to "__Secure-1PAPISID",
        "SAPISID3PHASH" to "__Secure-3PAPISID"
    )

    fun sapisidAuthorization(
        cookie: String,
        origin: String,
        nowSeconds: Long = System.currentTimeMillis() / 1000L
    ): String? {
        val parts = authSchemes.mapNotNull { (scheme, name) ->
            val sid = CookieJar.get(cookie, name)?.trim().orEmpty()
            if (sid.isEmpty()) return@mapNotNull null
            val digest = sha1Hex("$nowSeconds $sid $origin")
            "$scheme ${nowSeconds}_$digest"
        }
        return parts.takeIf { it.isNotEmpty() }?.joinToString(" ")
    }

    internal fun sha1Hex(input: String): String {
        val bytes = MessageDigest.getInstance("SHA-1").digest(input.toByteArray(Charsets.UTF_8))
        val chars = CharArray(bytes.size * 2)
        val hex = "0123456789abcdef"
        for (i in bytes.indices) {
            val v = bytes[i].toInt() and 0xFF
            chars[i * 2] = hex[v ushr 4]
            chars[i * 2 + 1] = hex[v and 0x0F]
        }
        return String(chars)
    }
}

// Encrypts YouTube Music session records at rest using AndroidKeyStore AES-256-GCM.
internal class SessionVault(context: Context) {
    private val file = File(context.filesDir, "ytm_session.bin")
    private val tmpFile = File(context.filesDir, "ytm_session.bin.tmp")
    private val keyAlias = "yada_ytm_session_v1"

    private fun secretKey(): SecretKey {
        val store = KeyStore.getInstance("AndroidKeyStore").apply { load(null) }
        (store.getKey(keyAlias, null) as? SecretKey)?.let { return it }
        val generator = KeyGenerator.getInstance(KeyProperties.KEY_ALGORITHM_AES, "AndroidKeyStore")
        val spec = KeyGenParameterSpec.Builder(
            keyAlias,
            KeyProperties.PURPOSE_ENCRYPT or KeyProperties.PURPOSE_DECRYPT
        )
            .setBlockModes(KeyProperties.BLOCK_MODE_GCM)
            .setEncryptionPaddings(KeyProperties.ENCRYPTION_PADDING_NONE)
            .setKeySize(256)
            .build()
        generator.init(spec)
        return generator.generateKey()
    }

    @Synchronized
    fun save(plaintext: String) {
        if (plaintext.isEmpty()) {
            clear()
            return
        }
        val cipher = Cipher.getInstance("AES/GCM/NoPadding")
        cipher.init(Cipher.ENCRYPT_MODE, secretKey())
        val iv = cipher.iv
        val raw = plaintext.toByteArray(Charsets.UTF_8)
        val encrypted = try {
            cipher.doFinal(raw)
        } finally {
            raw.fill(0)
        }
        val out = ByteArray(2 + iv.size + encrypted.size)
        out[0] = 1
        out[1] = iv.size.toByte()
        System.arraycopy(iv, 0, out, 2, iv.size)
        System.arraycopy(encrypted, 0, out, 2 + iv.size, encrypted.size)
        tmpFile.writeBytes(out)
        if (!tmpFile.renameTo(file)) {
            file.writeBytes(out)
            tmpFile.delete()
        }
    }

    @Synchronized
    fun load(): String {
        if (!file.exists()) return ""
        return runCatching {
            val data = file.readBytes()
            if (data.size < 16 || data[0].toInt() != 1) return ""
            val ivLen = data[1].toInt() and 0xFF
            if (ivLen !in 12..16 || data.size <= 2 + ivLen + 16) return ""
            val iv = data.copyOfRange(2, 2 + ivLen)
            val body = data.copyOfRange(2 + ivLen, data.size)
            val cipher = Cipher.getInstance("AES/GCM/NoPadding")
            cipher.init(Cipher.DECRYPT_MODE, secretKey(), GCMParameterSpec(128, iv))
            val plain = cipher.doFinal(body)
            try {
                String(plain, Charsets.UTF_8)
            } finally {
                plain.fill(0)
            }
        }.getOrDefault("")
    }

    @Synchronized
    fun clear() {
        tmpFile.delete()
        file.delete()
    }
}
