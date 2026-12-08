$CurrentBuild = [System.Environment]::OSVersion.Version.Build
$RequiredBuild = 26100

if ($CurrentBuild -lt $RequiredBuild) {
    Write-Error "Wrong Windows build: $CurrentBuild. Requires $RequiredBuild or newer."
    exit 1
}

Write-Host "Valid Windows build: $CurrentBuild. Requires $RequiredBuild or newer."