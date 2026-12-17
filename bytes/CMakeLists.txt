add_library(
  bytes 
  
  STATIC 
    bytes.cpp
    bytes.h
)

target_include_directories(bytes PUBLIC ${PROJECT_SOURCE_DIR}/src)
