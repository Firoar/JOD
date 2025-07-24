cmake_minimum_required(VERSION 3.10)


project(my_compiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_BUILD_TYPE Debug)


set(SOURCES main.cpp lexer/myLexer.cpp error/errorHandle.cpp lexer/utilities.cpp ast/ast.h  parser/myParser.cpp parser/utilities.cpp preetyPrint/preetyPrint.cpp semanticChecker/mySemanticChecker.cpp semanticChecker/utilities.cpp )

add_executable(my_compiler ${SOURCES})

target_include_directories(my_compiler PRIVATE ${PROJECT_SOURCE_DIR}/lexer ${PROJECT_SOURCE_DIR}/error)

