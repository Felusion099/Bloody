using System;
using System.Diagnostics;
using System.Net;
using System.Linq;
using System.Windows.Forms;
using System.Web.Script.Serialization;
using System.Text.RegularExpressions;
using System.Reflection;

class Updates {
    const string Repo = "Felusion099/Bloody";
    public class Asset { public string name { get; set; } }
    public class Release {
        public string tag_name { get; set; }
        public bool draft { get; set; }
        public Asset[] assets { get; set; }
    }
    static Version Rank(string tag) {
        var m = Regex.Match(tag ?? "", @"^v(\d{1,6})\.(\d{1,6})\.(\d{1,6})(?:-alpha\.(\d{1,6}))?$");
        if (!m.Success) return null;
        return new Version(int.Parse(m.Groups[1].Value), int.Parse(m.Groups[2].Value),
            int.Parse(m.Groups[3].Value), m.Groups[4].Success ? int.Parse(m.Groups[4].Value) : int.MaxValue);
    }
    static string SelectRelease(string json, string installed) {
        var releases = new JavaScriptSerializer().Deserialize<Release[]>(json);
        return releases.Where(r => !r.draft && Rank(r.tag_name) != null &&
            Rank(r.tag_name) > Rank(installed) && r.assets != null &&
            r.assets.Any(a => a.name == "Bloody-Setup-" + r.tag_name + "-windows-x64.exe"))
            .OrderByDescending(r => Rank(r.tag_name)).Select(r => r.tag_name).FirstOrDefault();
    }
    [STAThread]
    static int Main(string[] args) {
        string installed = Assembly.GetExecutingAssembly().GetCustomAttribute<AssemblyInformationalVersionAttribute>().InformationalVersion;
        const string title = "Bloody updates";
        if (args.Length == 1 && args[0] == "--self-test") {
            string test = "[{\"tag_name\":\"v1.0.0-alpha.10\",\"assets\":[{\"name\":\"Bloody-Setup-v1.0.0-alpha.10-windows-x64.exe\"}]},{\"tag_name\":\"v2.0.0\",\"assets\":[]}]";
            return SelectRelease(test,"v1.0.0-alpha.9") == "v1.0.0-alpha.10" &&
                SelectRelease(test,"v1.0.0") == null && Rank(installed) != null &&
                SelectRelease(test.Replace("{\"tag_name\"", "{\"draft\":true,\"tag_name\""),"v0.0.1") == null &&
                Rank("v1.0.0/other") == null ? 0 : 1;
        }
        string page = "https://github.com/" + Repo + "/releases";
        string prompt;
        try {
            ServicePointManager.SecurityProtocol = SecurityProtocolType.Tls12;
            var req = (HttpWebRequest)WebRequest.Create("https://api.github.com/repos/" + Repo + "/releases?per_page=30");
            req.Timeout = req.ReadWriteTimeout = 15000;
            req.UserAgent = "Bloody-Update-Check/" + installed;
            req.AllowAutoRedirect = false;
            string next;
            using (var response = req.GetResponse())
            using (var sr = new System.IO.StreamReader(response.GetResponseStream()))
                next = SelectRelease(sr.ReadToEnd(),installed);
            if (next == null) {
                MessageBox.Show("Installed: " + installed + "\nNo newer Windows installer found on GitHub.",title);
                return 0;
            }
            page += "/tag/" + next;
            prompt = "Bloody " + next + " is available.\nInstalled: " + installed +
                "\n\nOpen the GitHub release? Save your tabs, close Bloody and run the new Setup file to upgrade.";
        } catch (Exception) {
            prompt = "Could not check for updates. Open the official GitHub releases page instead?";
        }
        if (MessageBox.Show(prompt,title,MessageBoxButtons.YesNo,MessageBoxIcon.Information) == DialogResult.Yes)
            try { Process.Start(new ProcessStartInfo(page){UseShellExecute=true}); }
            catch { MessageBox.Show(page,title); }
        return 0;
    }
}
