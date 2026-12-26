# Optional privileged ETW capture. Run independently from the latency trials.
# Invoke from a Visual Studio developer shell. No shared logger is stopped.
param(
    [Parameter(Mandatory)][string]$Exe,
    [Parameter(Mandatory)][string]$Directory,
    [string]$PresentMon
)
$ErrorActionPreference = 'Stop'
$Exe = (Resolve-Path -LiteralPath $Exe).Path
$dir = (New-Item -ItemType Directory -Path $Directory).FullName
$instance = "YadaStartup$PID"
$tracing = $false
$monitor = $null
if (Get-Command dumpbin.exe -ErrorAction SilentlyContinue) {
    & dumpbin.exe /imports $Exe | Out-File "$dir\imports.txt"
    & dumpbin.exe /headers $Exe | Out-File "$dir\headers.txt"
}
try {
    if (Get-Command wpr.exe -ErrorAction SilentlyContinue) {
        & wpr.exe -start GeneralProfile -filemode -instancename $instance 2>&1 | Tee-Object "$dir\wpr.log"
        $tracing = $LASTEXITCODE -eq 0
    }
    if ($PresentMon) {
        $monitor = Start-Process -FilePath $PresentMon -ArgumentList @(
            '--session_name', ($instance + 'Present'), '--process_name', 'YadaMusic.exe',
            '--timed', '7', '--terminate_after_timed', '--qpc_time',
            '--output_file', ('"{0}\frames.csv"' -f $dir)
        ) -PassThru -WindowStyle Hidden -RedirectStandardError "$dir\stderr.txt" -RedirectStandardOutput "$dir\stdout.txt"
        Start-Sleep -Milliseconds 500
    }
    & py "$PSScriptRoot\startup_probe.py" $Exe --count 2 --duration 2100 --handoff --out "$dir\probe.jsonl"
    if ($LASTEXITCODE) { Write-Warning 'Interaction failure. Check the individual records.' }
} finally {
    if ($tracing) {
        & wpr.exe -stop "$dir\startup.etl" -instancename $instance
        if ($LASTEXITCODE) { Write-Warning "Check the status of WPR instance $instance." }
    } else {
        Write-Warning 'No WPR trace was started. QPC samples are still usable.'
    }
    if ($monitor) {
        if ($monitor.WaitForExit(12000)) {
            Write-Output "PresentMon exit code $($monitor.ExitCode)"
        }
        if (!(Test-Path -LiteralPath "$dir\frames.csv")) { Write-Warning 'No presentation ETW data.' }
    }
}
