add_library(
  bmp 
  
  STATIC 
    bmp.cpp
    bmp.h
)

target_include_directories(bmp PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(
  bmp 

  PRIVATE 
    bytes
)
