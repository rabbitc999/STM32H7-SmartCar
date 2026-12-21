# 搜索学不会电磁场看教程
# 第九课，AI识别数字，电赛题目智能送药小车需要识别数字，现在，我们先收集数据

import time
import os
import sys

from media.sensor import *
from media.display import *
from media.media import *
from time import ticks_ms
from machine import FPIOA
from machine import Pin
from machine import PWM
from machine import Timer
import time

sensor = None

def create_folder(folder_path):
    """创建数据集目录；目录已存在时忽略异常，保证重复运行不中断。

    Args:
        folder_path: 待创建的目录路径。
    """
    try:
        os.mkdir(folder_path)
    except BaseException:
        pass

def draw_image_to_screen(img):
    """把 1920×1080 的采集帧等比缩放到 800×480 屏幕并居中显示。

    Args:
        img: sensor 采集到的原始图像对象。
    """
    show_img = image.Image(800, 480, image.RGB565)
    show_img.draw_rectangle(0, 0, 800, 480, color=(0, 0, 0), fill=True)
    show_img.draw_image(img, 0, 15, x_scale=1/2.4, y_scale=1/2.4)
    Display.show_image(show_img)

try:
    print("camera_test")
    fpioa = FPIOA()
    fpioa.help()
    fpioa.set_function(53, FPIOA.GPIO53)

    key = Pin(53, Pin.IN, Pin.PULL_DOWN)

    sensor = Sensor(width=1920, height=1080)
    sensor.reset()

    # 鼠标悬停在函数上可以查看允许接收的参数
    sensor.set_framesize(width=1920, height=1080)
    sensor.set_pixformat(Sensor.RGB565)

    Display.init(Display.ST7701, width=800, height=480, to_ide=True)
    # 初始化媒体管理器
    MediaManager.init()
    # 启动 sensor
    sensor.run()
    clock = time.clock()

    counter = 0
    save_folder = "/data/batch_1_images"
    create_folder(save_folder)
    class_id = -1

    while True:
        clock.tick()
        os.exitpoint()
        img = sensor.snapshot(chn=CAM_CHN_ID_0)
        if key.value() == 1:
            class_id = class_id + 1
            folder_path = "{}/ID{}".format(save_folder, class_id)
            create_folder(folder_path)
            for i in range(3):
                img = sensor.snapshot(chn=CAM_CHN_ID_0)
                img.draw_string_advanced(50, 50, 80, "will collect {} class in {} s".format(class_id, 3-i), color=(255, 255, 0))
                draw_image_to_screen(img)
                time.sleep_ms(1000)
            # 每个类别连拍 100 张，倒计时结束前不再响应按键
            counter = 100
            continue
        if counter > 0:
            time.sleep_ms(50)
            file_name = "ID{}_{}.jpg".format(class_id, counter)
            # 先压缩为 JPEG 再写盘，95 的质量在样本体积与识别精度间折中
            save_img = img.compress(95)
            file_path = "{}/ID{}/{}".format(save_folder, class_id, file_name)
            with open(file_path, 'wb') as f:
                f.write(save_img)
            img.draw_string_advanced(50, 150, 80, "Image saved as:", color=(255, 0, 255))
            img.draw_string_advanced(50, 250, 80, file_name, color=(0, 255, 255))
            counter -= 1

        img.draw_string_advanced(50, 50, 80, "FPS: {}".format(clock.fps()), color=(255, 0, 0))
        draw_image_to_screen(img)

except KeyboardInterrupt as e:
    print("用户停止: ", e)
except BaseException as e:
    print(f"异常: {e}")
finally:
    if isinstance(sensor, Sensor):
        sensor.stop()
    Display.deinit()
    os.exitpoint(os.EXITPOINT_ENABLE_SLEEP)
    time.sleep_ms(100)
    MediaManager.deinit()
