# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\PlaneController_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\PlaneController_autogen.dir\\ParseCache.txt"
  "PlaneController_autogen"
  )
endif()
