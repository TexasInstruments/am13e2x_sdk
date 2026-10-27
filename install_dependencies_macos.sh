#!/bin/bash
#
# - This script installs dependant packages needed to build the SDK
# - Make sure you have admin/sudo permissions to install packages
# - This script also adds the packages to user's PATH variable, if required
# - Specific versions of the packages are not important so the latest are
#   installed
#
# This is a user/customer facing script. TI internal developers will need
# additional tools for their development and those should NOT be added to
# to this script.
#
set -e

# Check if Homebrew is installed
if ! command -v brew &> /dev/null; then
    echo "Homebrew is not installed. Please install Homebrew first:"
    echo "/bin/bash -c \"\$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""
    exit 1
fi

brew update || { echo "Failed to update Homebrew"; exit 1; }
brew install ninja graphviz make cmake || { echo "Failed to install dependencies"; exit 1; }
