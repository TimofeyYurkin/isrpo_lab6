add_library(
  output 
  
  STATIC 
    output.cpp
    output.h
)

target_include_directories(output PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(
  output 
  
  PUBLIC 
    args 
    bmp 
    watermark
)
