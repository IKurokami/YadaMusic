using System;
using System.Collections.Generic;
using System.IO;
using System.IO.Compression;
using System.Net;
using System.Reflection;
using System.Security.Cryptography;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows.Forms;

// The updater lives beside the player so both can be replaced together.
// Only the small launcher and the Inno uninstaller live outside versions/.
internal static class Update
{
#if FULL
    const string Edition = "Full";
#else
    const string Edition = "Lite";
#endif
    const string Releases = "https://github.com/IKurokami/YadaMusic/releases/";
    static readonly DirectoryInfo Current = new DirectoryInfo(AppDomain.CurrentDomain.BaseDirectory);
    static readonly string Versions = Current.Parent.FullName;
    static readonly string Root = Current.Parent.Parent.FullName;
    static readonly string Active = Path.Combine(Root, "active.txt");
    static readonly string Previous = Path.Combine(Root, "previous.txt");
    static readonly string Disabled = Path.Combine(Root, "updates.off");
    static readonly string Stage = Path.Combine(Versions, ".stage");
    static readonly UTF8Encoding Utf8 = new UTF8Encoding(false, true);
    static bool automatic;

    sealed class Asset
    {
        public string Name, Hash;
        public long Size;
    }

    static void Fetch(string path, Action<Stream> consume)
    {
#if TEST
        using (var file = File.OpenRead(Path.Combine(Root, "fixture", path))) consume(file);
#else
        var request = (HttpWebRequest)WebRequest.Create(Releases + path);
        request.UserAgent = "YadaMusic-" + Edition + "/" + Current.Name;
        request.Timeout = 20000;
        request.ReadWriteTimeout = 30000;
        using (var response = (HttpWebResponse)request.GetResponse())
        using (var input = response.GetResponseStream())
        {
            if (response.StatusCode != HttpStatusCode.OK || response.ResponseUri.Scheme != "https")
                throw new InvalidDataException("Invalid update response.");
            consume(input);
        }
#endif
    }

    static void Copy(Stream source, Stream dest, long limit)
    {
        var buffer = new byte[65536];
        int count;
        while ((count = source.Read(buffer, 0, buffer.Length)) != 0)
        {
            if ((limit -= count) < 0) throw new InvalidDataException("Update exceeds its size limit.");
            dest.Write(buffer, 0, count);
        }
    }

    static Version ParseVersion(string value)
    {
        Version v;
        if (!Regex.IsMatch(value, @"\A[0-9]+\.[0-9]+\.[0-9]+\z") ||
            !Version.TryParse(value, out v) || v.ToString() != value || value.Length > 32)
            throw new InvalidDataException("Invalid version.");
        return v;
    }

    static Version Manifest(List<Asset> assets)
    {
        string manifest;
        using (var data = new MemoryStream())
        {
            Fetch("latest/download/YadaMusic-" + Edition + ".manifest", s => Copy(s, data, 512 * 1024));
            manifest = Utf8.GetString(data.ToArray());
        }
        int split = manifest.IndexOf('\n');
        if (split < 1) throw new InvalidDataException("Missing signature.");
        var signature = Convert.FromBase64String(manifest.Substring(0, split));
        var body = manifest.Substring(split + 1);
        using (var key = new RSACryptoServiceProvider(new CspParameters(24)))
        using (var reader = new StreamReader(Assembly.GetExecutingAssembly().GetManifestResourceStream("public.xml")))
        {
            key.PersistKeyInCsp = false;
            key.FromXmlString(reader.ReadToEnd());
            if (!key.VerifyData(Utf8.GetBytes(body), CryptoConfig.MapNameToOID("SHA256"), signature))
                throw new InvalidDataException("Invalid update signature.");
        }
        var lines = body.TrimEnd('\n').Split('\n');
        var header = lines[0].Split('\t');
        if (header.Length != 3 || header[0] != "YadaMusic-v1" || header[1] != Edition)
            throw new InvalidDataException("Wrong edition or update format.");
        var names = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        for (int i = 1; i < lines.Length; ++i)
        {
            var fields = lines[i].Split('\t');
            long size;
            if (fields.Length != 3 || !Regex.IsMatch(fields[0], @"\A[a-f0-9]{64}\z") ||
                !long.TryParse(fields[1], out size) || size < 0 || size > 1024L * 1024 * 1024 ||
                fields[2].Length > 160 || !names.Add(fields[2]))
                throw new InvalidDataException("Invalid update entry.");
            foreach (string part in fields[2].Split('/'))
                if (!Regex.IsMatch(part, @"\A[a-zA-Z0-9_-][a-zA-Z0-9_.-]*\z") || part.EndsWith(".") ||
                    Regex.IsMatch(part, @"^(CON|NUL|AUX|PRN|COM\d|LPT\d)(\.|$)", RegexOptions.IgnoreCase))
                    throw new InvalidDataException("Unsafe update path.");
            assets.Add(new Asset { Hash = fields[0], Name = fields[2], Size = size });
        }
        if (!names.Contains("YadaMusic.exe") || !names.Contains("YadaUpdate.exe"))
            throw new InvalidDataException("Incomplete release.");
        return ParseVersion(header[2]);
    }

    static bool Matches(string path, Asset asset)
    {
        var info = new FileInfo(path);
        if (!info.Exists || info.Length != asset.Size) return false;
        using (var stream = info.OpenRead())
        using (var hash = SHA256.Create())
            return BitConverter.ToString(hash.ComputeHash(stream)).Replace("-", "").ToLowerInvariant() == asset.Hash;
    }

    static void Prepare(Version version, Asset asset)
    {
        var dest = Path.Combine(Stage, asset.Name);
        var old = Path.Combine(Current.FullName, asset.Name);
        Directory.CreateDirectory(Path.GetDirectoryName(dest));
        var existing = new FileInfo(old);
        if (existing.Exists && existing.Length == asset.Size)
        {
            File.Copy(old, dest);
            if (Matches(dest, asset)) return;
            File.Delete(dest);
        }
        Fetch("download/v" + version + "/yada-" + asset.Hash + ".gz", input => {
            using (var gzip = new GZipStream(input, CompressionMode.Decompress))
            using (var file = File.Open(dest, FileMode.CreateNew, FileAccess.Write, FileShare.None))
                Copy(gzip, file, asset.Size);
        });
        if (!Matches(dest, asset)) throw new InvalidDataException("Corrupt file: " + asset.Name);
    }

    static void RemoveTree(string path)
    {
        if (!Directory.Exists(path)) return;
        if ((File.GetAttributes(path) & FileAttributes.ReparsePoint) != 0)
            throw new IOException("Unexpected link in update directory.");
        foreach (var dir in Directory.GetDirectories(path)) RemoveTree(dir);
        foreach (var file in Directory.GetFiles(path)) File.Delete(file);
        Directory.Delete(path);
    }

    static void CleanOldVersions()
    {
        var keep = File.Exists(Previous) ? File.ReadAllText(Previous).Trim() : "";
        foreach (var dir in new DirectoryInfo(Versions).GetDirectories())
        {
            if (dir.Name == Current.Name || dir.Name == keep ||
                !Regex.IsMatch(dir.Name, @"\A[0-9]+\.[0-9]+\.[0-9]+\z")) continue;
            if (!File.Exists(Path.Combine(dir.FullName, "YadaUpdate.exe"))) continue;
            // Don't partially remove the assets of an older, still-running player.
            var player = Path.Combine(dir.FullName, "YadaMusic.exe");
            try
            {
                if (File.Exists(player))
                    using (File.Open(player, FileMode.Open, FileAccess.ReadWrite, FileShare.None)) {}
            }
            catch (IOException) { continue; }
            catch (UnauthorizedAccessException) { continue; }
            try { RemoveTree(dir.FullName); }
            catch (IOException) { } // A previous player may still be running.
            catch (UnauthorizedAccessException) { }
        }
    }

    static void DisplayVersion(Version version)
    {
#if !TEST
        const string path = @"Software\Microsoft\Windows\CurrentVersion\Uninstall\YadaMusic.Windows." + Edition + "_is1";
        try
        {
            using (var key = Microsoft.Win32.Registry.CurrentUser.OpenSubKey(path, true))
                if (key != null && string.Equals((key.GetValue("InstallLocation") as string ?? "").TrimEnd('\\'),
                    Root, StringComparison.OrdinalIgnoreCase))
                    key.SetValue("DisplayVersion", version.ToString());
        }
        catch (Exception) { /* The version switch has already committed. */ }
#endif
    }

    static string Check()
    {
        var installed = ParseVersion(File.ReadAllText(Active).Trim());
        if (Current.Name != installed.ToString())
            return "Version " + installed + " is ready. Reopen YadaMusic to use it.";
        CleanOldVersions();
        RemoveTree(Stage);
        var assets = new List<Asset>();
        var next = Manifest(assets);
        if (next <= installed) return "YadaMusic " + Edition + " " + installed + " is up to date.";

        var target = Path.Combine(Versions, next.ToString());
        Directory.CreateDirectory(Stage);
        try
        {
            Parallel.ForEach(assets, new ParallelOptions { MaxDegreeOfParallelism = 3 },
                             asset => Prepare(next, asset));
            if (automatic && File.Exists(Disabled)) return "Automatic updates are disabled.";
            Directory.Move(Stage, target);
            // Commit only after the entire directory has been verified on disk.
            var temp = Active + ".tmp";
            File.WriteAllText(temp, next.ToString(), Utf8);
            File.Replace(temp, Active, Previous);
            DisplayVersion(next);
        }
        finally { RemoveTree(Stage); }
        return "YadaMusic " + Edition + " " + next + " is ready. Reopen YadaMusic to use it.";
    }

    static int Main(string[] args)
    {
        bool startup = args.Length == 1 && args[0] == "--startup";
        automatic = startup || (args.Length == 1 && args[0] == "--auto");
        if (automatic && File.Exists(Disabled)) return 0;
        string message;
        int code = 0;
        try
        {
            if (Current.Parent.Name != "versions" || !File.Exists(Active) ||
                File.ReadAllText(Path.Combine(Root, "edition.txt")) != Edition) return 2;
            ServicePointManager.SecurityProtocol = SecurityProtocolType.SystemDefault;
            using (var gate = new FileStream(Path.Combine(Root, "update.lock"), FileMode.OpenOrCreate,
                FileAccess.ReadWrite, FileShare.None, 1, FileOptions.DeleteOnClose))
            {
                // Startup and manual checks reset the interval for periodic workers.
                var stamp = Path.Combine(Root, "checked");
                if (automatic)
                {
                    if (File.Exists(Disabled) || Current.Name != File.ReadAllText(Active).Trim()) return 0;
                    if (!startup)
                    {
                        var elapsed = DateTime.UtcNow - File.GetLastWriteTimeUtc(stamp);
                        if (elapsed >= TimeSpan.Zero && elapsed < TimeSpan.FromHours(6)) return 0;
                    }
                }
                File.WriteAllText(stamp, "");
                message = Check();
            }
        }
        catch (Exception ex)
        {
            code = 1;
            var web = ex.GetBaseException() as WebException;
            var response = web == null ? null : web.Response as HttpWebResponse;
            if (response != null && response.StatusCode == HttpStatusCode.NotFound)
                message = "The update for this edition is not published yet.";
            else
                message = "Update failed. Your installed version is unchanged.\n\n" + ex.GetBaseException().Message;
        }
#if TEST
        Console.WriteLine(message);
#else
        if (!automatic) MessageBox.Show(message, "YadaMusic " + Edition, MessageBoxButtons.OK,
                                      code == 0 ? MessageBoxIcon.Information : MessageBoxIcon.Warning);
#endif
        return code;
    }
}
