#!/bin/bash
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
set -e
sudo apt update || { echo "Failed to update package lists"; exit 1; }
sudo apt install -y ninja-build graphviz make cmake || { echo "Failed to install dependencies"; exit 1; }
