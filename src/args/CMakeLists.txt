add_library(
  args 
  
  STATIC 
    args.cpp
    args.h
)

target_include_directories(args PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(
  args 
  
  PUBLIC 
    watermark
)
