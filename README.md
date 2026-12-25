# Binary Search Tree GUI

An academic C++ desktop project that visualizes a Binary Search Tree (BST) and supports common BST operations through a Windows GUI.

## Features present in the source
- Insert values (duplicate values are ignored)
- Delete values
- Find and highlight the minimum and maximum nodes
- Find predecessor and successor values
- Clear the tree
- Draw nodes and connecting branches; minimum/maximum highlighting blinks

## Technologies
- C++11
- Win32 API / GDI
- Binary Search Tree implemented with dynamically allocated linked nodes

## Requirements
- Windows
- MinGW-w64 g++ or another compatible Windows C++ compiler
- CMake 3.20+ (optional if using the batch build script)

## Build with MinGW
Double-click `build-mingw.bat` from this folder, or run:

```bash
g++ -std=c++11 -O2 -Wall -Wextra bst_gui.cpp -o BSTGui.exe -mwindows -lgdi32 -luser32
```

## Build with CMake
```bash
cmake -S . -B build
cmake --build build --config Release
```

## Usage
Enter an integer in the input box, then choose an operation. Minimum and Maximum highlight the corresponding node. Predecessor and Successor report the closest smaller/larger value, respectively. Clear removes all nodes.

## Notes
- This project uses the Windows API and is not portable to macOS/Linux without a GUI rewrite.
- The node-positioning routine was adjusted to calculate the total node count once per redraw rather than once per node.
- The source has not been compiled or run in this environment because a Windows toolchain/runtime is unavailable here. Test it on Windows before publishing screenshots or claiming a successful build.
- Add genuine screenshots of the running application to `screenshots/` before publishing.

## Project type
Academic / Practice Project — not professional work experience.
