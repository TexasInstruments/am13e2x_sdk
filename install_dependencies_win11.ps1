#
# - This script installs dependant packages needed to build the SDK
# - Make sure you have admin/sudo permissions to install packages
# - This script also adds the packages to user's PATH variable, if required
# - Specific versions of the packages are not important so the latest are
#   install
#
# This is a user/customer facing script. TI internal developers will need
# additional tools for their development and those should NOT be added to
# to this script.
#

Write-Host "Installing dependencies ..."
Write-Host "Installing graphviz ..."
winget install Graphviz.Graphviz
Write-Host "Installing cmake ..."
winget install Kitware.Cmake
function Add-Path {
    param(
        [string]$NewPath
    )
    $currentUserPath = [System.Environment]::GetEnvironmentVariable("Path", [System.EnvironmentVariableTarget]::User)
    if ($currentUserPath -notlike "*$NewPath*") {
        Write-Host "Adding path '$NewPath' to user's PATH ..."
        $updatedUserPath = "$currentUserPath;$NewPath"
        [System.Environment]::SetEnvironmentVariable("Path", $updatedUserPath, [System.EnvironmentVariableTarget]::User)
    } else {
        Write-Host "The path '$NewPath' already exists in user's PATH !!!"
    }
}

# Below paths are not added by default as part of installation, so add it here
Add-Path -NewPath "C:\Program Files\Graphviz\bin"

Write-Host "Installing dependencies ... DONE !!!"
Write-Host "IMPORTANT: Close and re-open your shell and/or IDE for the changes to take effect !!!"