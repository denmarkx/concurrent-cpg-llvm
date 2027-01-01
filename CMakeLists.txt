cmake_minimum_required(VERSION 3.23)
project(CCPG)

include(CTest)
enable_testing()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_EXTENSIONS OFF)
set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Choose the type of build." FORCE)

find_package(LLVM 21.1.8 REQUIRED CONFIG)
find_package(yaml-cpp REQUIRED)

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

set(LLVM_LINK_COMPONENTS Core Support Analysis IRReader Passes)
llvm_map_components_to_libnames(LLVM_LIBS ${LLVM_LINK_COMPONENTS})

set(SOURCES
    andersen/Andersen.cpp
    andersen/AndersenInfo.cpp
    andersen/ConstraintCollect.cpp
    andersen/ConstraintSolving.cpp
    andersen/ExternalLibrary.cpp
    andersen/NodeFactory.cpp
    andersen/NodeMap.cxx
    andersen/PointsToAnalysis.cxx
    graph/base/GraphNode.cxx
    graph/base/NodeManager.cxx
    # subgraph/ControlFlowGraph.cxx
    parsing/GraphParserPass.cxx
    # parsing/Neo4jBuilder.cxx
    program/ProgramAnalysis.cxx
    program/OperationSummary.cxx
    program/AtomicNormalization.cxx
    program/CallGraph.cxx
    analysis/ThreadResolver.cxx
    analysis/ThreadLoopAnalysis.cxx
    analysis/SyncModel.cxx
    analysis/MemoryModel.cxx
    analysis/Lockset.cxx
    analysis/MHParallel.cxx
    analysis/MemoryModelRelations.cxx
    analysis/SharedObjects.cxx
    analysis/AnalysisRun.cxx
    program/ModuleLoader.cxx
    analysis/LockOrder.cxx
    graph/export/GraphExport.cxx
    graph/export/BoltSink.cxx
    graph/export/BoltTransport.cxx
    andersen/HeapTypes.cxx
    analysis/Evidence.cxx
    analysis/Ownership.cxx
    analysis/OwnershipOf.cxx
)

# TODO: check if theres an actual find for this
set(NEO4J_INCLUDE_DIR "/usr/local/include")
set(NEO4J_LIBRARY_DIR "/usr/local/lib")

add_library(CCPG_A STATIC ${SOURCES})
target_link_libraries(CCPG_A PUBLIC ${LLVM_LIBS} yaml-cpp neo4j-client)
target_link_directories(CCPG_A PUBLIC ${NEO4J_LIBRARY_DIR})
target_include_directories(CCPG_A PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} ${NEO4J_INCLUDE_DIR})

add_executable(CCPG main.cxx)
target_link_libraries(CCPG PUBLIC CCPG_A)

# TODO: this is a hack for std::jthread.
# neo4jbuilder needs to use std::thread instead.

if (APPLE)
    target_compile_options(CCPG PRIVATE -fexperimental-library)
    target_link_options(CCPG PRIVATE -lc++)
endif()

file(GLOB TESTS CONFIGURE_DEPENDS tests/Test*.cxx)
foreach(src ${TESTS})
    get_filename_component(name ${src} NAME_WE)
    add_executable(${name} ${src})
    target_link_libraries(${name} PRIVATE CCPG_A)
    add_test(NAME ${name} COMMAND ${name})
endforeach()

add_executable(CProfileTest tests/candidate_tests/CProfileTest.cxx)
target_link_libraries(CProfileTest PRIVATE CCPG_A)

set(PROG_TESTS
    c
    cxx
    rust
    win32
    rustPL
)

foreach(TEST ${PROG_TESTS})
    file(GLOB TEST_FILES CONFIGURE_DEPENDS tests/candidate_tests/${TEST}/*.ll)
    if (${TEST} STREQUAL "c")
        set(PROFILE "posix")
    elseif (${TEST} STREQUAL "rustPL")
        set(PROFILE "rust")
    else()
        set(PROFILE ${TEST})
    endif()
    foreach(src ${TEST_FILES})
        get_filename_component(FILE_NAME ${src} NAME)
        add_test(NAME ${src} COMMAND CProfileTest "${FILE_NAME}" "${PROFILE}" "${TEST}")
        set_tests_properties(${src} PROPERTIES LABELS "${TEST}")
    endforeach()
endforeach()
