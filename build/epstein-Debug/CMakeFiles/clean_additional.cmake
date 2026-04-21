# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\apteka_praktica_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\apteka_praktica_autogen.dir\\ParseCache.txt"
  "apteka_praktica_autogen"
  )
endif()
