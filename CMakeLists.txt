cmake_minimum_required(VERSION 3.16)
project(RoyalChess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)       # Handles Q_OBJECT moc generation
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core Widgets Network
)

# ── Include paths ──────────────────────────────────────────────────────────────
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# ── Sources ────────────────────────────────────────────────────────────────────
set(SOURCES
    src/main.cpp
    src/Board.cpp
    src/AI.cpp
    src/DataMgr.cpp
    src/NetworkManager.cpp
    src/BoardWidget.cpp
    src/MainWindow.cpp
)

set(HEADERS
    include/Types.h
    include/Board.h
    include/AI.h
    include/DataMgr.h
    include/NetworkManager.h
    include/BoardWidget.h
    include/MainWindow.h
)

add_executable(RoyalChess ${SOURCES} ${HEADERS})

target_link_libraries(RoyalChess PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)
