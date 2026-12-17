add_library(
  watermark 
  
  STATIC 
    watermark.cpp
    watermark.h
)

target_include_directories(watermark PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(
  watermark 
  
  PUBLIC 
    bmp
)
