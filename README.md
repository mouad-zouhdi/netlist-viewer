# Netlist Viewer

A **Netlist Viewer** for digital circuits, written in C++ and Qt6.  
This tool allows you to visualize and inspect circuit components and their connections from XML netlist files.

---

## Features

- Load and display circuit netlists (`.xml` files)
- Display basic digital components (transistors, logic gates, half-adders, etc.)
- Interactive visualization using Qt Widgets
- Modular and extendable design

---

## Project Structure
```
netlist-viewer/
├── src/                    # Source code (.cpp and .h)
│   ├── main.cpp
│   ├── Cell.cpp / Cell.h
│   └── ...
├── resources/
│   ├── icons/              # Button icons for Qt
│   └── cells/              # XML netlist files
├── CMakeLists.txt          # Main CMake configuration
├── README.md
├── LICENSE
└── build/                  # Out-of-source build directory (ignored by Git)
```

---

## Prerequisites

- **Qt6** (Core, Widgets, Gui)
- **LibXml2**
- **C++17 compatible compiler**
- **CMake >= 3.16**

> Make sure Qt6 is installed on your system.  
> On Linux, you can use the Qt installer or your package manager.  
> On Windows/macOS, ensure Qt bin directory is in your PATH.

---

## Build Instructions

1. Clone the repository:
```bash
git clone https://github.com/mouad-zouhdi/netlist-viewer.git
cd netlist-viewer
```

2. Create a build directory and navigate into it:
```bash
mkdir build
cd build
```

3. Run CMake to configure the project:
```bash
cmake ../ -DCMAKE_PREFIX_PATH=/path/to/Qt/6.8.1/gcc_64/lib/cmake
```

Replace `/path/to/Qt/...` with the Qt installation path on your system.  
On Linux, you can also add Qt to your PATH and CMake may detect it automatically.

4. Build the project:
```bash
make
```

5. Run the executable:
```bash
./project
```

---

## Project Usage

- Place your `.xml` netlist files in `resources/cells/`
- By default, the `halfadder.xml` file will be loaded in the graphical interface, but you can load another file by going to **File > Open** and specifying the name of the XML file you want to display
- In **File > Instance List**, you can find the list of all instances used in the currently loaded XML file. You can also display them if their description exists
- In **File > Cell List**, you can find the list of all cells used in the currently loaded XML file. You can also display them if their description exists
- The **Tools** menu allows you to zoom in, zoom out, and save an image of the currently displayed XML

---

## Notes

- The project uses out-of-source builds, so the `build/` directory can be deleted and rebuilt safely
- To render the display, the program reads the XML file and progressively builds a tree of C++ objects, which is then displayed in the Qt interface. To ensure that the object tree correctly corresponds to the initial XML description, it is reconstructed from the object tree and displayed in the terminal for verification
