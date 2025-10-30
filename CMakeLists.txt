cmake_minimum_required(VERSION 3.16)
project(SCHEMATIC)

# Définir le chemin vers le dossier source
set(SCHEMATIC_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

# Options de compilation
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -g -fPIC")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
set(CMAKE_INSTALL_PREFIX "${CMAKE_CURRENT_SOURCE_DIR}/install")

# Trouver les bibliothèques nécessaires
find_package(LibXml2 REQUIRED)

# Qt6
set(Qt6_DIR "$ENV{HOME}/Qt/6.8.1/gcc_64/lib/cmake/Qt6")
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

# Ajouter le dossier source aux includes
include_directories(
    ${SCHEMATIC_SOURCE_DIR}
    ${LIBXML2_INCLUDE_DIR}
    ${Qt6Core_INCLUDE_DIRS}
    ${Qt6Widgets_INCLUDE_DIRS}
    ${Qt6Gui_INCLUDE_DIRS}
)

# Liste des fichiers d'en-têtes
set(includes
    ${SCHEMATIC_SOURCE_DIR}/Indentation.h
    ${SCHEMATIC_SOURCE_DIR}/XmlUtil.h
    ${SCHEMATIC_SOURCE_DIR}/Point.h
    ${SCHEMATIC_SOURCE_DIR}/Box.h
    ${SCHEMATIC_SOURCE_DIR}/Term.h
    ${SCHEMATIC_SOURCE_DIR}/Net.h
    ${SCHEMATIC_SOURCE_DIR}/Instance.h
    ${SCHEMATIC_SOURCE_DIR}/Node.h
    ${SCHEMATIC_SOURCE_DIR}/Line.h
    ${SCHEMATIC_SOURCE_DIR}/Shape.h
    ${SCHEMATIC_SOURCE_DIR}/Symbol.h
    ${SCHEMATIC_SOURCE_DIR}/Cell.h
)

# Liste des fichiers MOC
set(mocIncludes
    ${SCHEMATIC_SOURCE_DIR}/SaveCellDialog.h
    ${SCHEMATIC_SOURCE_DIR}/OpenCellDialog.h
    ${SCHEMATIC_SOURCE_DIR}/CellWidget.h
    ${SCHEMATIC_SOURCE_DIR}/CellViewer.h
    ${SCHEMATIC_SOURCE_DIR}/InstancesModel.h
    ${SCHEMATIC_SOURCE_DIR}/InstancesWidget.h
    ${SCHEMATIC_SOURCE_DIR}/CellsLib.h
    ${SCHEMATIC_SOURCE_DIR}/CellsModel.h
)

# Liste des fichiers sources
set(cpps
    ${SCHEMATIC_SOURCE_DIR}/Indentation.cpp
    ${SCHEMATIC_SOURCE_DIR}/XmlUtil.cpp
    ${SCHEMATIC_SOURCE_DIR}/Point.cpp
    ${SCHEMATIC_SOURCE_DIR}/Box.cpp
    ${SCHEMATIC_SOURCE_DIR}/Term.cpp
    ${SCHEMATIC_SOURCE_DIR}/Net.cpp
    ${SCHEMATIC_SOURCE_DIR}/Instance.cpp
    ${SCHEMATIC_SOURCE_DIR}/Node.cpp
    ${SCHEMATIC_SOURCE_DIR}/Line.cpp
    ${SCHEMATIC_SOURCE_DIR}/Shape.cpp
    ${SCHEMATIC_SOURCE_DIR}/Symbol.cpp
    ${SCHEMATIC_SOURCE_DIR}/Cell.cpp
    ${SCHEMATIC_SOURCE_DIR}/SaveCellDialog.cpp
    ${SCHEMATIC_SOURCE_DIR}/OpenCellDialog.cpp
    ${SCHEMATIC_SOURCE_DIR}/CellWidget.cpp
    ${SCHEMATIC_SOURCE_DIR}/CellViewer.cpp
    ${SCHEMATIC_SOURCE_DIR}/InstancesModel.cpp
    ${SCHEMATIC_SOURCE_DIR}/InstancesWidget.cpp
    ${SCHEMATIC_SOURCE_DIR}/CellsLib.cpp
    ${SCHEMATIC_SOURCE_DIR}/CellsModel.cpp
    ${SCHEMATIC_SOURCE_DIR}/Main.cpp
)

# Générer les fichiers MOC
qt_wrap_cpp(mocCpps ${mocIncludes})

# Définir l'exécutable
add_executable(project ${cpps} ${mocCpps})

# Lier les bibliothèques
target_link_libraries(project Qt6::Core Qt6::Widgets Qt6::Gui ${LIBXML2_LIBRARIES})

# Installer l'exécutable et les headers
install(TARGETS project DESTINATION bin)
install(FILES ${includes} ${mocIncludes} DESTINATION include)
