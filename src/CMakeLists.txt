add_subdirectory(args)
add_subdirectory(bytes)
add_subdirectory(bmp)
add_subdirectory(watermark)
add_subdirectory(output)

add_executable(app main.cpp)

target_link_libraries(
  app 
  
  PRIVATE 
    args 
    bmp 
    watermark 
    output
)
