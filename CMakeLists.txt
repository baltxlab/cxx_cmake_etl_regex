cmake_minimum_required (VERSION 4.2.3)
set(CMAKE_COMPILE_WARNING_AS_ERROR ON)


# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("etl")

add_executable (etl "ETL.cpp"  "ListNode.h" "DblList.cpp" "DblList.h" "FileIO.cpp"  "FileIO.h")

set_property(TARGET etl PROPERTY CXX_STANDARD 20)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()


