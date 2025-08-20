cmake_minimum_required(VERSION 3.8)
project(rover_hardware)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(Eigen3 REQUIRED)

# Find pigpio library
set(PIGPIO_LIBRARY "/usr/local/lib/libpigpiod_if2.so")
if(NOT EXISTS ${PIGPIO_LIBRARY})
  message(FATAL_ERROR "pigpio library not found at: ${PIGPIO_LIBRARY}")
else()
  message(STATUS "Found pigpio library: ${PIGPIO_LIBRARY}")
endif()

add_library(
  autonomous_rover
  SHARED
  hardware/DiffDrivePi.cpp
  hardware/hardware.cpp
)

target_compile_features(autonomous_rover PUBLIC cxx_std_17)
target_include_directories(autonomous_rover PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  /usr/local/include
)

ament_target_dependencies(
  autonomous_rover PUBLIC
  hardware_interface
  pluginlib
  rclcpp
  rclcpp_lifecycle
)

target_link_libraries(autonomous_rover PUBLIC ${PIGPIO_LIBRARY})

pluginlib_export_plugin_description_file(hardware_interface diffdrivepi_plugin.xml)

add_executable(encoder_calibration_node
  src/encoder_calibration_node.cpp
)

ament_target_dependencies(encoder_calibration_node
  rclcpp
  sensor_msgs
)

install(TARGETS autonomous_rover
  DESTINATION lib
)

install(TARGETS
  autonomous_rover
  encoder_calibration_node
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY include/
  DESTINATION include/
)

install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

install(DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config
)

install(DIRECTORY description/
  DESTINATION share/${PROJECT_NAME}/description
)
install(FILES diffdrivepi_plugin.xml
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
