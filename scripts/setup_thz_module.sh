#!/bin/bash

# Script to set up THz module in ns-3 and rebuild
# This script must be run from the project root directory

set -e  # Exit on error

echo "=== THz Module Setup Script ==="
echo ""

# Check if we're in the right directory
if [ ! -d "ThZ_module/thz" ]; then
    echo "Error: ThZ_module/thz directory not found!"
    echo "Please run this script from the project root directory."
    exit 1
fi

# Find ns-3 installation
NS3_DIR=""
if [ -d "../ns-allinone-3.38/ns-3.38" ]; then
    NS3_DIR="../ns-allinone-3.38/ns-3.38"
elif [ -d "~/ns-allinone-3.38/ns-3.38" ]; then
    NS3_DIR="~/ns-allinone-3.38/ns-3.38"
elif [ -d "/mnt/f/Agent_Projects/ns-allinone-3.38/ns-3.38" ]; then
    NS3_DIR="/mnt/f/Agent_Projects/ns-allinone-3.38/ns-3.38"
else
    echo "Error: ns-3 installation not found!"
    echo "Please install ns-3 or set NS3_DIR environment variable."
    exit 1
fi

echo "Found ns-3 at: $NS3_DIR"
echo ""

# Check if THz module already exists in contrib
if [ -d "$NS3_DIR/contrib/thz" ]; then
    echo "THz module already exists in ns-3 contrib directory."
    read -p "Do you want to overwrite it? (y/n) " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        echo "Skipping THz module copy."
    else
        echo "Removing existing THz module..."
        rm -rf "$NS3_DIR/contrib/thz"
        echo "Copying THz module to ns-3 contrib directory..."
        cp -r ThZ_module/thz "$NS3_DIR/contrib/"
        echo "THz module copied successfully."
    fi
else
    echo "Copying THz module to ns-3 contrib directory..."
    cp -r ThZ_module/thz "$NS3_DIR/contrib/"
    echo "THz module copied successfully."
fi

echo ""
echo "Building ns-3 with THz module..."
cd "$NS3_DIR"

# Configure ns-3
echo "Configuring ns-3..."
./ns3 configure --enable-examples --enable-tests

# Build ns-3
echo "Building ns-3 (this may take 10-30 minutes)..."
./ns3 build

echo ""
echo "=== Setup Complete ==="
echo ""
echo "ns-3 has been built with the THz module."
echo "You can now build the refactored project:"
echo "  cd build"
echo "  cmake .."
echo "  make -j\$(nproc)"
echo ""
