cmake_minimum_required(VERSION 3.23)
project(CCPG)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(LLVM 20.1.8 REQUIRED CONFIG)
include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

set(LLVM_LINK_COMPONENTS Core Support Analysis IRReader)
llvm_map_components_to_libnames(LLVM_LIBS ${LLVM_LINK_COMPONENTS})

set(SOURCES
    graph/base/GraphNode.cxx
    graph/base/NodeManager.cxx
    subgraph/ControlFlowGraph.cxx
    parsing/GraphParserPass.cxx
    parsing/PrimitiveIDPass.cxx
    parsing/Neo4jBuilder.cxx
)

add_executable(CCPG main.cxx ${SOURCES})
target_link_libraries(CCPG PUBLIC ${LLVM_LIBS} neo4j-client)
target_include_directories(CCPG PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
