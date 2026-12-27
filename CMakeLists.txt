#该cmakeLists.txt功能
#用于交叉编译LVGL项目移植到开发板IMX6ULL上显示

cmake_minimum_required(VERSION 3.10)# 声明此CMake配置文件的最低版本要求为3.10，低于此版本的CMake可能无法正确解析配置

set(CMAKE_SYSTEM_NAME Linux)# 设置目标系统名称为Linux，表明编译产物将运行在Linux系统上
set(CMAKE_SYSTEM_PROCESSOR arm)# 设置目标系统处理器架构为ARM，说明编译产物适用于ARM架构的设备（此处指IMX6ULL开发板）

# 指定C交叉编译器路径，使用arm-linux-gnueabihf-gcc为IMX6ULL开发板编译C代码，这需要针对不同开发板选择合适的交叉编译器
# 开发板的官方文档通常会明确指出推荐或适配的交叉编译工具链，下载合适的编译器后指定其路径
set(CMAKE_C_COMPILER /opt/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-gcc)
# 指定C++交叉编译器路径，使用arm-linux-gnueabihf-g++为IMX6ULL开发板编译C++代码，如果没有使用C++，此行以及下面的CXX规则可以去掉
set(CMAKE_CXX_COMPILER /opt/gcc-linaro-7.5.0-2019.12-x86_64_arm-linux-gnueabihf/bin/arm-linux-gnueabihf-g++)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O2")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O2")

# 此处用于定义项目的基本信息，我仅定义项目名称为GUI_LVGL_IMX6ULL，标识当前是针对IMX6ULL的LVGL GUI项目
project(LVGL_DEMO)

set(CMAKE_C_STANDARD 99)# 设置C语言标准为C99，LVGL官方支持C99及以上标准
set(CMAKE_CXX_STANDARD 17)# 设置C++语言标准为C17
set(CMAKE_CXX_STANDARD_REQUIRED ON)# 强制要求使用指定的C++标准，若编译器不支持则会报错

# 指定可执行文件的输出目录为项目根目录下的bin文件夹，这样，我们的编译好对于开发板的可执行文件则会存在当前目录下的bin目录下，
#${PROJECT_SOURCE_DIR}代表的是CMakeLists.txt所在的路径
#${CMAKE_BINARY_DIR}代表的是当前CMakeLists.txt所在目录的build目录
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DLV_CONF_INCLUDE_SIMPLE")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -I${PROJECT_SOURCE_DIR}")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DNDEBUG=1")

################## 添加libyuv支持 ###################
set(LIBYUV_ROOT "/home/coco/arm-libyuv/libyuv" CACHE PATH "Path to libyuv")

# 验证libyuv路径
if(NOT EXISTS ${LIBYUV_ROOT}/libyuv.a)
    message(FATAL_ERROR "libyuv.a not found at ${LIBYUV_ROOT}")
else()
    message(STATUS "Using libyuv from: ${LIBYUV_ROOT}")
endif()

# 添加libyuv头文件路径
include_directories(${LIBYUV_ROOT}/include)

# 添加libyuv库
add_library(libyuv STATIC IMPORTED)
set_target_properties(libyuv PROPERTIES
    IMPORTED_LOCATION ${LIBYUV_ROOT}/libyuv.a
)

################## 添加 FreeType 支持 ###################
set(FREETYPE_ROOT "/home/coco/arm-freetype/_freetype_install" CACHE PATH "Path to FreeType")

# 验证 FreeType 路径
if(NOT EXISTS "${FREETYPE_ROOT}/include/freetype2/ft2build.h")
    message(FATAL_ERROR "FreeType not found at ${FREETYPE_ROOT}")
else()
    message(STATUS "Using FreeType from: ${FREETYPE_ROOT}")
endif()

# 添加 FreeType 头文件路径
include_directories(${FREETYPE_ROOT}/include)
include_directories(${FREETYPE_ROOT}/include/freetype2)
link_directories(${FREETYPE_ROOT}/lib)

################## 添加 D-Bus 支持 ###################
set(DBUS_ROOT "/home/coco/arm-dbus/_dbus_install" CACHE PATH "Path to libdbus")

# 验证 D-Bus 路径
if(NOT EXISTS "${DBUS_ROOT}/include/dbus-1.0/dbus/dbus.h")
    message(FATAL_ERROR "libdbus headers not found at ${DBUS_ROOT}/include/dbus-1.0")
else()
    message(STATUS "Using libdbus from: ${DBUS_ROOT}")
endif()

# D-Bus 头文件路径（注意 arch-dependent 路径）
include_directories(${DBUS_ROOT}/include/dbus-1.0)
include_directories(${DBUS_ROOT}/lib/dbus-1.0/include)
link_directories(${DBUS_ROOT}/lib)

###################递归处理 lvgl 内部的构建逻辑（编译 lvgl 源码、处理它的依赖等 ）###################################
# 添加lvgl子目录，CMake会自动查找该目录下的CMakeLists.txt并执行，完成LVGL库的编译和配置
add_subdirectory(lvgl) 
add_subdirectory(lv_drivers)

set(FFMPEG_LIB "/home/coco/arm-ffmpeg/_ffmpeg_install/lib")
set(X264_LIB   "/home/coco/arm-ffmpeg/_x264_install/lib")
set(ALSA_LIB   "/home/coco/arm-ffmpeg/alsa_install/lib")
set(ALSA_INC   "/home/coco/arm-ffmpeg/alsa_install/include")

link_directories(${FFMPEG_LIB} ${X264_LIB} ${ALSA_LIB})

add_subdirectory(multimedia)

#########################################头文件处理#################################################
# custom 和 generated 中的代码需要引用彼此的头文件以及 LVGL 的头文件（如 lv_conf.h、lvgl/lvgl.h 等）。通过include_directories 暴露这些头文件的路径，全局可用（对所有源文件类型，即在调用头文件的名称即可，无需查找相对位置，如#include "../../lvgl.h",添加后可以直接#include "lvgl.h",编译器会在你所添加的搜索路径下去找该头文件，就不会因为粗心导致编译错误找不到头文件了）
#添加头文件搜索路径，确保编译器能找到以下目录中的头文件
include_directories(
    ${PROJECT_SOURCE_DIR}          # 项目根目录，如上所说（包含lv_conf.h等全局配置头文件）
    ${PROJECT_SOURCE_DIR}/ui/custom   # custom目录（GUI guider生成的用户自定义代码的头文件）
    ${PROJECT_SOURCE_DIR}/ui/generated# generated目录（GUI Guider自动生成的UI头文件）
    ${PROJECT_SOURCE_DIR}/ui/generated/guider_customer_fonts # 自定义字体相关头文件
    ${PROJECT_SOURCE_DIR}/ui/generated/guider_fonts # 自动生成的字体相关头文件
    ${PROJECT_SOURCE_DIR}/lvgl     # LVGL库的头文件目录
    ${PROJECT_SOURCE_DIR}/lv_drivers     # LVGL驱动文件目录
    ${PROJECT_SOURCE_DIR}/ui/Edclock  # 添加gui guider dclock组件目录
    ${PROJECT_SOURCE_DIR}/ui/Eanalogclock  # 添加gui guider analogclock组件目录
    ${PROJECT_SOURCE_DIR}/ui/Ekeyboard  # 添加gui guider keyboard组件目录
    ${PROJECT_SOURCE_DIR}/dev  # 添加设备代码
    ${PROJECT_SOURCE_DIR}/dev/audio  # ALSA mixer
    ${PROJECT_SOURCE_DIR}/ipc  # 添加 IPC 层代码
    ${ALSA_INC}  # ALSA 头文件路径
)

#########################################源文件处理##################################################
# GUI Guider 生成的代码分散在 custom（用户逻辑）和 generated（自动 UI 代码）中，需递归收集所有 .c 文件
# 递归查找custom目录下所有.c文件，并存入CUSTOM_SOURCES变量
file(GLOB_RECURSE CUSTOM_SOURCES "${PROJECT_SOURCE_DIR}/ui/custom/*.c")
# 递归查找generated目录下所有.c文件，并存入GENERATED_SOURCES变量
file(GLOB_RECURSE GENERATED_SOURCES "${PROJECT_SOURCE_DIR}/ui/generated/*.c")
file(GLOB_RECURSE DCLOCK_SOURCES "${PROJECT_SOURCE_DIR}/ui/Edclock/*.c")
file(GLOB_RECURSE ANALOGDCLOCK_SOURCES "${PROJECT_SOURCE_DIR}/ui/Eanalogclock/*.c")
file(GLOB_RECURSE KEYBOARD_SOURCES "${PROJECT_SOURCE_DIR}/ui/Ekeyboard/*.c")
# 设备（camera）
set(DEV_SOURCES "${PROJECT_SOURCE_DIR}/dev/camera_hardware.c")

# 传感器融合 + 倒车训练 + 评分引擎（运行在 lvgl_demo 主进程）
set(FUSION_SOURCES
    "${PROJECT_SOURCE_DIR}/dev/sensor_fusion.c"
    "${PROJECT_SOURCE_DIR}/dev/can_if.c"
    "${PROJECT_SOURCE_DIR}/dev/sim_sensor.c"
    "${PROJECT_SOURCE_DIR}/dev/reverse_training.c"
    "${PROJECT_SOURCE_DIR}/dev/scoring_engine.c"
    "${PROJECT_SOURCE_DIR}/dev/storage_mgr.c"
)

################## SQLite 支持（成绩落库 / 规则下发） ###################
# 交叉工具链的 buildroot sysroot 里已有 libsqlite3；找不到时 storage_mgr 自动降级为 JSONL
set(SQLITE3_SYSROOT "/home/coco/linux/100ask_imx6ull-sdk/ToolChain/arm-buildroot-linux-gnueabihf_sdk-buildroot/arm-buildroot-linux-gnueabihf/sysroot" CACHE PATH "buildroot sysroot containing sqlite3")
if(EXISTS "${SQLITE3_SYSROOT}/usr/include/sqlite3.h"
   AND EXISTS "${SQLITE3_SYSROOT}/usr/lib/libsqlite3.so")
    # 注意：不加全局 include_directories(sysroot/usr/include)——buildroot 的 C 头文件会
    # 插到 g++ C++ 标准头搜索路径前面，导致 vision_service.cpp(OpenCV/C++) 的 <cstdlib> 解析错乱。
    # 只给真正用到 sqlite3.h 的目标单独加 include（见下面 target_include_directories）。
    add_definitions(-DSTORAGE_USE_SQLITE3)
    set(SQLITE3_INC "${SQLITE3_SYSROOT}/usr/include")
    # 用绝对路径链接：不能用 link_directories 指向 buildroot sysroot 的 usr/lib，
    # 那里的 libc.so 是 ld script（GROUP(/lib/libc.so.6 ...)），会劫持全工程的 libc 链接。
    set(SQLITE3_LIB "${SQLITE3_SYSROOT}/usr/lib/libsqlite3.so")
    # 该库由 buildroot(glibc 2.29+) 编译，宿主 linaro 工具链 libc 版本较旧，
    # 链接期会报 fcntl64@GLIBC_2.28 / log@GLIBC_2.29 未定义；
    # 这些符号由目标板根文件系统提供，链接期允许共享库内部未定义即可。
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--allow-shlib-undefined")
    message(STATUS "SQLite3 enabled: ${SQLITE3_LIB}")
else()
    set(SQLITE3_LIB "")
    message(STATUS "SQLite3 not found, storage_mgr falls back to JSONL")
endif()

# 音频混音器（独立模块）
set(AUDIO_MIXER_SOURCES "${PROJECT_SOURCE_DIR}/dev/audio/alsa_mixer.c")
# IPC 层源文件
file(GLOB_RECURSE IPC_SOURCES "${PROJECT_SOURCE_DIR}/ipc/*.c")
file(GLOB_RECURSE SERVICE_SOURCES "${PROJECT_SOURCE_DIR}/services/service_manager.c")

# 定义驱动源文件列表，包含LVGL的帧缓冲显示驱动和输入设备驱动
set(DIRVER_SOURCES
    lv_drivers/display/fbdev.c  # Linux帧缓冲显示驱动（用于屏幕输出）
    lv_drivers/indev/evdev.c             # 输入设备驱动（用于处理触摸、按键等输入）
    )

# 创建名为my_gui_app的可执行文件，并指定其依赖的源文件
add_executable(lvgl_demo 
    main.c           # 程序入口主文件
    ${CUSTOM_SOURCES}# 包含custom目录下的所有用户自定义逻辑代码
    ${GENERATED_SOURCES}# 包含generated目录下的所有自动生成UI代码
    ${DIRVER_SOURCES}# 包含LVGL的显示和输入驱动代码
    ${DCLOCK_SOURCES}# gui guider dclock组件
    ${ANALOGDCLOCK_SOURCES}# gui guider analogclock组件
    ${KEYBOARD_SOURCES}# gui guider keyboard组件
    ${DEV_SOURCES} # 外设（camera）
    ${FUSION_SOURCES} # 传感器融合 + 倒车训练
    ${IPC_SOURCES} # IPC 层
    ${SERVICE_SOURCES} # 服务管理器
)

# 为my_gui_app可执行文件链接所需的库
target_link_libraries(lvgl_demo
                        PRIVATE 
                        freetype           # 链接FreeType库
                        lvgl               # 链接LVGL库
                        lvgl::demos
                        lv_drivers         # 链接lvgl驱动库
                        #lvgl::thorvg       # 链接LVGL依赖的thorvg矢量图形库
                        m                  # 链接数学库（部分LVGL功能依赖）
                        dl                 # 链接动态加载库（用于运行时加载动态库）
                        pthread            # 链接线程库（LVGL的多线程功能依赖）
                        libyuv
                        multimedia
                        dbus-1             # D-Bus 进程间通信
                        rt                 # 共享内存（shm_open）
                        ${SQLITE3_LIB}     # SQLite 成绩落库（缺失时为空）
                     )
if(SQLITE3_INC)
    target_include_directories(lvgl_demo PRIVATE "${SQLITE3_INC}")
endif()

################## OBD-II 服务进程 ###################
add_executable(obd2_service
    services/obd2_service.c
    dev/obd2_drv.c
    dev/can_if.c
)

target_link_libraries(obd2_service PRIVATE
    pthread
    dbus-1
)

################## 板端只读成绩查询（imx6ull 只查询，不做管理） ###################
add_executable(score_query
    tools/score_query.c
    dev/storage_mgr.c
    dev/scoring_engine.c
)
target_link_libraries(score_query PRIVATE pthread ${SQLITE3_LIB})
if(SQLITE3_INC)
    target_include_directories(score_query PRIVATE "${SQLITE3_INC}")
endif()

################## Camera 服务进程 ###################
add_executable(camera_service
    services/camera_service.c
    ${DEV_SOURCES}
)

target_link_libraries(camera_service PRIVATE
    pthread
    dbus-1
    dl
    rt
)

################## 音频服务进程 ###################
add_executable(audio_service
    services/audio_service.c
    ${AUDIO_MIXER_SOURCES}
)

target_link_libraries(audio_service PRIVATE
    pthread
    dbus-1
    asound             # ALSA 音频（音量控制）
    m                  # 数学库（powf）
)

################## MPU6050 服务进程 ###################
add_executable(mpu6050_service
    services/mpu6050_service.c
    dev/mpu6050_drv.c
)

target_link_libraries(mpu6050_service PRIVATE
    pthread
    dbus-1
    m
)

################## UWB 服务进程 ###################
add_executable(uwb_service
    services/uwb_service.c
    dev/uwb_driver.c
)

target_link_libraries(uwb_service PRIVATE
    pthread
    dbus-1
    rt
)

################## Media 服务进程 ###################
add_executable(media_service
    services/media_service.c
)

target_link_libraries(media_service PRIVATE
    multimedia
    pthread
    dbus-1
    rt
    dl
)

################## CAM 车边距识别服务（OpenCV 4.5.5 ARM 静态库） ###################
set(OPENCV_ARM_ROOT "/home/coco/arm-OpenCV/install" CACHE PATH "ARM OpenCV 4.5.5 install dir")
if(EXISTS "${OPENCV_ARM_ROOT}/lib/libopencv_core.a")
    add_executable(vision_service
        services/vision_service.cpp
    )
    target_include_directories(vision_service PRIVATE
        "${OPENCV_ARM_ROOT}/include/opencv4"
    )
    # 静态库有相互依赖（core/imgproc/imgcodecs 与 3rdparty），用 --start-group 包起来
    target_link_libraries(vision_service PRIVATE
        -Wl,--start-group
        "${OPENCV_ARM_ROOT}/lib/libopencv_imgcodecs.a"
        "${OPENCV_ARM_ROOT}/lib/libopencv_imgproc.a"
        "${OPENCV_ARM_ROOT}/lib/libopencv_core.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/liblibjpeg-turbo.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/liblibpng.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/liblibtiff.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/liblibwebp.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/liblibopenjp2.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/libzlib.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/libittnotify.a"
        "${OPENCV_ARM_ROOT}/lib/opencv4/3rdparty/libtegra_hal.a"
        -Wl,--end-group
        pthread
        dl
        rt
        m
    )
    set_target_properties(vision_service PROPERTIES
        LINKER_LANGUAGE CXX
        LINK_FLAGS "-static-libstdc++ -static-libgcc"
    )
    message(STATUS "vision_service enabled: OpenCV at ${OPENCV_ARM_ROOT}")
else()
    message(STATUS "OpenCV not found at ${OPENCV_ARM_ROOT}, vision_service skipped")
endif()