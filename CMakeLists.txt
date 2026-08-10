cmake_minimum_required(VERSION 3.23)
project(CCPG)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(LLVM 17.0.6 REQUIRED CONFIG)
include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

set(LLVM_LINK_COMPONENTS Core Support Analysis IRReader)
llvm_map_components_to_libnames(LLVM_LIBS ${LLVM_LINK_COMPONENTS})

set(SOURCES
	graph/base/GraphNode.cxx
	graph/base/NodeManager.cxx
	graph/nodes/FunctionNode.cxx
	graph/nodes/BasicBlockNode.cxx
	graph/nodes/AllocaNode.cxx
	graph/nodes/StoreNode.cxx
	graph/nodes/LoadNode.cxx
	graph/nodes/ConstantIntNode.cxx
	parsing/GraphParserPass.cxx
	parsing/Neo4jBuilder.cxx
)

add_executable(CCPG main.cxx ${SOURCES})
target_link_libraries(CCPG PUBLIC ${LLVM_LIBS} neo4j-client)
target_include_directories(CCPG PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
