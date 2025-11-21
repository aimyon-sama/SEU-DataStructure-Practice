cmake_minimum_required(VERSION 3.30)
project(DataStructure)

set(CMAKE_CXX_STANDARD 20)

set(SOURCES
    main.cpp
    matrix/matrix.cpp
    matrix/cache.cpp
    matrix/simulation.cpp
    ExternalSort/ExternalSort.cpp
    ExternalSort_LoserTree/Reader.cpp
    ExternalSort_LoserTree/LoserTree.cpp
    ExternalSort_LoserTree/ExternalSortLoserTree.cpp
    KWayMerge/BufferPool.cpp
    KWayMerge/Writer.cpp
    KWayMerge/KWayMerge.cpp
    KWayMerge/KBufferReader.cpp
)

add_executable(DataStructure ${SOURCES})

target_include_directories(DataStructure PRIVATE
    .
    matrix
    ExternalSort
    ExternalSort_LoserTree
    KWayMerge
    tools
)
