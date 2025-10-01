#!/bin/bash

# Social Network Graph System Build Script

echo "🌐 Building Social Network Graph System..."

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "📋 Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the project
echo "🔨 Building project..."
cmake --build . --config Release

# Check if build was successful
if [ $? -eq 0 ]; then
    echo "✅ Build successful!"
    echo ""
    echo "🚀 To run the program:"
    echo "   ./social_graph"
    echo ""
    echo "🧪 To run tests:"
    echo "   ./social_graph_tests"
    echo ""
    echo "📁 Build files are in the 'build' directory"
else
    echo "❌ Build failed!"
    exit 1
fi
