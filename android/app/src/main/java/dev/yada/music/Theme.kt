@file:OptIn(ExperimentalMaterial3ExpressiveApi::class)

package dev.yada.music

import android.os.Build
import androidx.compose.foundation.isSystemInDarkTheme
import androidx.compose.material3.ColorScheme
import androidx.compose.material3.ExperimentalMaterial3ExpressiveApi
import androidx.compose.material3.MaterialExpressiveTheme
import androidx.compose.material3.MotionScheme
import androidx.compose.material3.darkColorScheme
import androidx.compose.material3.dynamicDarkColorScheme
import androidx.compose.material3.dynamicLightColorScheme
import androidx.compose.material3.lightColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.runtime.CompositionLocalProvider
import androidx.compose.runtime.remember
import androidx.compose.runtime.rememberCoroutineScope
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.LocalRippleConfiguration
import androidx.compose.ui.MotionDurationScale
import androidx.compose.ui.input.InputMode
import androidx.compose.ui.platform.LocalInputModeManager
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext

// Warm editorial Material 3 Expressive palette modeled after YadaMusic desktop
// (warm honey primary + sage mint secondary + warm espresso/cream tonal layers).
internal val YadaDarkScheme: ColorScheme = darkColorScheme(
    primary = Color(0xFFF3C66E),
    onPrimary = Color(0xFF3E2C05),
    primaryContainer = Color(0xFF563F0E),
    onPrimaryContainer = Color(0xFFFFE0A3),
    secondary = Color(0xFF8CD1A4),
    onSecondary = Color(0xFF0A391E),
    secondaryContainer = Color(0xFF1F5033),
    onSecondaryContainer = Color(0xFFBDF2CD),
    tertiary = Color(0xFFFFB59B),
    onTertiary = Color(0xFF54200D),
    tertiaryContainer = Color(0xFF70331C),
    onTertiaryContainer = Color(0xFFFFDBD0),
    background = Color(0xFF15120C),
    onBackground = Color(0xFFF1ECE1),
    surface = Color(0xFF15120C),
    onSurface = Color(0xFFF1ECE1),
    surfaceVariant = Color(0xFF363026),
    onSurfaceVariant = Color(0xFFCBBFAD),
    surfaceContainerLowest = Color(0xFF0F0C08),
    surfaceContainerLow = Color(0xFF1D1912),
    surfaceContainer = Color(0xFF231E16),
    surfaceContainerHigh = Color(0xFF2D271D),
    surfaceContainerHighest = Color(0xFF393226),
    outline = Color(0xFF8F8473),
    outlineVariant = Color(0xFF473F33)
)

internal val YadaLightScheme: ColorScheme = lightColorScheme(
    primary = Color(0xFF7B570D),
    onPrimary = Color(0xFFFFFFFF),
    primaryContainer = Color(0xFFFFDFA0),
    onPrimaryContainer = Color(0xFF2B1C00),
    secondary = Color(0xFF216B46),
    onSecondary = Color(0xFFFFFFFF),
    secondaryContainer = Color(0xFFB3EFCA),
    onSecondaryContainer = Color(0xFF042614),
    tertiary = Color(0xFF99462A),
    onTertiary = Color(0xFFFFFFFF),
    tertiaryContainer = Color(0xFFFFDBCF),
    onTertiaryContainer = Color(0xFF381002),
    background = Color(0xFFFAF6EE),
    onBackground = Color(0xFF1E1B16),
    surface = Color(0xFFFAF6EE),
    onSurface = Color(0xFF1E1B16),
    surfaceVariant = Color(0xFFE7DFD0),
    onSurfaceVariant = Color(0xFF524A3E),
    surfaceContainerLowest = Color(0xFFFFFFFF),
    surfaceContainerLow = Color(0xFFF4EFE5),
    surfaceContainer = Color(0xFFEEE8DC),
    surfaceContainerHigh = Color(0xFFE7E0D2),
    surfaceContainerHighest = Color(0xFFE0D8C8),
    outline = Color(0xFF7E7565),
    outlineVariant = Color(0xFFD2C9B8)
)

internal enum class ThemeMode(val label: String) {
    SYSTEM("Hệ thống"),
    LIGHT("Sáng"),
    DARK("Tối")
}

@Composable
internal fun YadaTheme(
    themeMode: ThemeMode,
    dynamic: Boolean,
    content: @Composable () -> Unit
) {
    val dark = when (themeMode) {
        ThemeMode.SYSTEM -> isSystemInDarkTheme()
        ThemeMode.LIGHT -> false
        ThemeMode.DARK -> true
    }
    val context = LocalContext.current
    val configuration = androidx.compose.ui.platform.LocalConfiguration.current
    val scheme = remember(context, dark, dynamic, configuration) {
        when {
            Build.VERSION.SDK_INT >= 31 && dynamic ->
                if (dark) dynamicDarkColorScheme(context) else dynamicLightColorScheme(context)
            dark -> YadaDarkScheme
            else -> YadaLightScheme
        }
    }
    MaterialExpressiveTheme(
        colorScheme = scheme,
        motionScheme = remember { MotionScheme.expressive() },
        content = content
    )
}

// A held physical control already has a contact shader. Avoid stacking
// Android's continuously running touch ripple over it. Keep keyboard focus,
// accessibility and platform feedback when motion is disabled.
@OptIn(ExperimentalMaterial3Api::class)
@Composable
internal fun PhysicalControls(content: @Composable () -> Unit) {
    val inherited = LocalRippleConfiguration.current
    if (inherited == null) {
        content()
        return
    }
    val scale = rememberCoroutineScope().coroutineContext[MotionDurationScale]
    val touch = LocalInputModeManager.current.inputMode == InputMode.Touch
    val physical = touch && scale?.scaleFactor != 0f
    CompositionLocalProvider(LocalRippleConfiguration provides if (physical) null else inherited, content = content)
}
