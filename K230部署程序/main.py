from libs.PipeLine import PipeLine, ScopedTiming
from libs.AIBase import AIBase
from libs.AI2D import Ai2d
import os,sys,gc,time,random,utime
import ujson
from media.media import *
from time import *
import nncase_runtime as nn
import ulab.numpy as np
import image
import aidemo
from machine import UART
from machine import FPIOA

# 每个ID需要发送的命令
send_commands = {
    'p11': b'beep stop\r\n',
    'p14': b'cond set 1 "dx>0.2 & abs(dy)<0.5" "t_dyaw:=100-dw" 180\r\n',
    'i11': b'cond set 1 "dx>0.2 & abs(dy)<0.5" "t_dyaw:=100-dw" 180\r\n',
    'p23': b'cond set 2 "dy>0.2 & abs(dx)<0.5" "t_dyaw:=-1.1*dw" 180\r\n',
    'i14': b'cond set 2 "dy>0.2 & abs(dx)<0.5" "t_dyaw:=-1.1*dw" 180\r\n',
    'p19': b'cond set 3 "dy<-0.2 & abs(dx)<0.5" "t_dyaw:=1.1*dw" 180\r\n',
    'i15': b'cond set 3 "dy<-0.2 & abs(dx)<0.5" "t_dyaw:=1.1*dw" 180\r\n',
    'pne': b'cond set 4 "abs(sx)>0.01" "stop_flag:=1" 180\r\n',
    'ps': b'cond set 4 "abs(sx)>0.01" "stop_flag:=1" 180\r\n',
    'pb': b'cond set 5 "dx>0.1 & abs(dy)<0.5" "t_dyaw:=100-dw"\r\n',
    'pn': b'cond set 6 "abs(sx)<0.05" "min_x:=0.05" 180\r\n',
    'p10': b'cond set 6 "abs(sx)<0.05" "min_x:=0.05" 180\r\n',
    'pnl': b'cond set 6 "abs(sx)<0.05" "min_x:=0.05" 180\r\n',
    'i9': b'beep 100 200 3\r\n',
    'pr40': b'cond del 9\r\n',
    'w46': b'cond set 9 "abs(sx)>0.15" "max_x:=0.15m" 180\r\n',
    'w55': b'cond set 10 "abs(sx)>0.15" "max_x:=0.15m" 180\r\n',
    'w57': b'cond set 10 "abs(sx)>0.15" "max_x:=0.15m" 180\r\n',
    'w34': b'cond set 10 "abs(sx)>0.15" "max_x:=0.15m" 180\r\n',
    'ip': b'cond set 10 "abs(sx)>0.15" "max_x:=0.15m" 180\r\n',
    'il50': b'cond set 10 "abs(sx)<0.15" "min_x:=0.15m" 180\r\n',
    'p20': b'cond set 11 "(dy>0.2 & abs(dx)<0.5) | (dy<-0.2 & abs(dx)<0.5)" "t_dyaw:=1.1*dw" 180\r\n',
    'i13': b'cond set 11 "(dy>0.2 & abs(dx)<0.5) | (dy<-0.2 & abs(dx)<0.5)" "t_dyaw:=1.1*dw" 180\r\n',
    'p28': b'cond set 12 "(dy>0.2 & abs(dx)<0.5) | (dx>0.2 & abs(dy)<0.5)" "t_dyaw:=-1.1*dw" 180\r\n',
    'i12': b'cond set 12 "(dy>0.2 & abs(dx)<0.5) | (dx>0.2 & abs(dy)<0.5)" "t_dyaw:=-1.1*dw" 180\r\n',
    'p21': b'cond set 13 "(dy<-0.2 & abs(dx)<0.5) | (dx>0.2 & abs(dy)<0.5)" "t_dyaw:=1.1*dw" 180\r\n',
    'i10': b'cond set 13 "(dy<-0.2 & abs(dx)<0.5) | (dx>0.2 & abs(dy)<0.5)" "t_dyaw:=1.1*dw" 180\r\n',
}

# 自定义YOLO检测类，继承自AIBase基类
class YOLO26App(AIBase):
    def __init__(self, kmodel_path, model_input_size, anchors, confidence_threshold=0.5, rgb888p_size=[224,224], display_size=[1920,1080], debug_mode=0):
        """初始化 YOLO 检测应用：加载模型配置并构建 Ai2d 预处理流程。

        Args:
            kmodel_path: kmodel 模型文件路径。
            model_input_size: 模型输入分辨率，格式为 [宽, 高]。
            anchors: 检测框锚点数据。
            confidence_threshold: 置信度阈值，低于该值的框被丢弃。
            rgb888p_size: 传感器输出图像尺寸，宽度向上对齐到 16 像素。
            display_size: 显示画布尺寸，宽度同样按 16 像素对齐。
            debug_mode: 调试模式标志，非 0 时启用各阶段耗时统计。
        """
        super().__init__(kmodel_path, model_input_size, rgb888p_size, debug_mode)  # 调用基类的构造函数
        self.class_id = ['i10', 'i11', 'i12', 'i13', 'i14', 'i15', 'i9', 'il50', 'ip', 'p10', 'p11', 'p14', 'p19', 'p20', 'p21', 'p23', 'p28', 'pb', 'pl40', 'pn', 'pne', 'pnl', 'pr40', 'ps', 'w34', 'w46', 'w55', 'w57']
        self.kmodel_path = kmodel_path  # 模型文件路径
        self.model_input_size = model_input_size  # 模型输入分辨率
        self.confidence_threshold = confidence_threshold  # 置信度阈值
        self.anchors = anchors  # 锚点数据，用于目标检测
        self.rgb888p_size = [ALIGN_UP(rgb888p_size[0], 16), rgb888p_size[1]]  # sensor给到AI的图像分辨率，并对宽度进行16的对齐
        self.display_size = [ALIGN_UP(display_size[0], 16), display_size[1]]  # 显示分辨率，并对宽度进行16的对齐
        self.debug_mode = debug_mode  # 是否开启调试模式
        self.ai2d = Ai2d(debug_mode)  # 实例化Ai2d，用于实现模型预处理
        self.ai2d.set_ai2d_dtype(nn.ai2d_format.NCHW_FMT, nn.ai2d_format.NCHW_FMT, np.uint8, np.uint8)  # 设置Ai2d的输入输出格式和类型

    # 配置预处理操作，这里使用了pad和resize，Ai2d支持crop/shift/pad/resize/affine，具体代码请打开/sdcard/app/libs/AI2D.py查看
    def config_preprocess(self, input_image_size=None):
        """配置 Ai2d 预处理链：按等比缩放计算 padding，再做 resize 到模型输入尺寸。

        Args:
            input_image_size: 可选的输入图像尺寸；为 None 时使用传感器输出尺寸。
        """
        with ScopedTiming("set preprocess config", self.debug_mode > 0):  # 计时器，如果debug_mode大于0则开启
            ai2d_input_size = input_image_size if input_image_size else self.rgb888p_size  # 初始化ai2d预处理配置，默认为sensor给到AI的尺寸，可以通过设置input_image_size自行修改输入尺寸
            top, bottom, left, right = self.get_padding_param()  # 获取padding参数
            print("padding: {} {} {} {}".format(top, bottom, left, right))
            self.ai2d.pad([0, 0, 0, 0, top, bottom, left, right], 0, [104, 117, 123])  # 填充边缘
            self.ai2d.resize(nn.interp_method.tf_bilinear, nn.interp_mode.half_pixel)  # 缩放图像
            self.ai2d.build([1,3,ai2d_input_size[1],ai2d_input_size[0]],[1,3,self.model_input_size[1],self.model_input_size[0]])  # 构建预处理流程

    # 自定义当前任务的后处理，results是模型输出array列表
    def postprocess(self, results):
        """解析模型输出并还原检测框坐标，返回待串口发送的类别与置信度列表。

        Args:
            results: 模型推理输出的数组列表，首个数组形状为 [1, 1, 300, 6]。

        Returns:
            list: 每个元素为 [x1, y1, x2, y2, 类别 ID, 置信度]。
        """
        det_res = []
        with ScopedTiming("postprocess", self.debug_mode > 0):
            # 输出形状为[1, 1, 300, 6]
            # 意思是，输出了300个框，每个框有6个数据，其中前4个数据是(x1,y1,x2,y2)，后面1个是类别对应的置信度，最后一个数据为类别信息
            # YOLO26算法不需要NMS极大值抑制
            for i in range(300):
                result = results[0][0][i]
                # 模型输出为量化值，需左移 4 位还原到 [0,1] 置信度
                score = result[4] * 16
                if score > 1:
                    score = 1
                ID = int(result[5])
                if score > confidence_threshold:
                    # 这里把位置信息恢复到1920 * 1080画布下的状态
                    x1 = result[0] * max(self.rgb888p_size) / max(self.model_input_size)
                    y1 = result[1] * max(self.rgb888p_size) / max(self.model_input_size)
                    x2 = result[2] * max(self.rgb888p_size) / max(self.model_input_size)
                    y2 = result[3] * max(self.rgb888p_size) / max(self.model_input_size)
                    det_res.append([x1, y1, x2, y2, self.class_id[ID], round(score, 2)])
        return det_res

    # 绘制检测结果到画面上
    def draw_result(self, pl, dets):
        """将检测框与类别标签绘制到图像流水线的 OSD 图层上。

        Args:
            pl: PipeLine 图像流水线对象，其 osd_img 为叠加图层。
            dets: postprocess 返回的检测结果列表。
        """
        with ScopedTiming("display_draw", self.debug_mode > 0):
            if dets:
                pl.osd_img.clear()  # 清除OSD图像
                for det in dets:
                    # 将检测框的坐标转换为显示分辨率下的坐标
                    x1, y1, x2, y2 = map(lambda x: int(round(x, 0)), det[:4])
                    x1 = x1 * self.display_size[0] // self.rgb888p_size[0]
                    y1 = y1 * self.display_size[1] // self.rgb888p_size[1]
                    x2 = x2 * self.display_size[0] // self.rgb888p_size[0]
                    y2 = y2 * self.display_size[1] // self.rgb888p_size[1]
                    pl.osd_img.draw_rectangle(x1, y1, x2 - x1, y2 - y1, color=(255, 0, 255, 0), thickness=2)  # 绘制矩形框
                    pl.osd_img.draw_string_advanced(x1, y1, 40, "{} {:.2f}".format(det[-2], det[-1]), color=(255, 0, 255, 255)) # 画标签和置信度
            else:
                pl.osd_img.clear()

    # 获取padding参数
    def get_padding_param(self):
        """按较小缩放比例计算四边 padding，避免输入图像在缩放时发生形变。

        Returns:
            tuple: (top, bottom, left, right) 四个方向的填充像素数。
        """
        dst_w = self.model_input_size[0]  # 模型输入宽度
        dst_h = self.model_input_size[1]  # 模型输入高度
        ratio_w = dst_w / self.rgb888p_size[0]  # 宽度缩放比例
        ratio_h = dst_h / self.rgb888p_size[1]  # 高度缩放比例
        ratio = min(ratio_w, ratio_h)  # 取较小的缩放比例
        new_w = int(ratio * self.rgb888p_size[0])  # 新宽度
        new_h = int(ratio * self.rgb888p_size[1])  # 新高度
        dw = (dst_w - new_w) / 2  # 宽度差
        dh = (dst_h - new_h) / 2  # 高度差
        top = int(round(0))
        bottom = int(round(dh * 2 + 0.1))
        left = int(round(0))
        right = int(round(dw * 2 - 0.1))
        return top, bottom, left, right

def find_highest_confidence_obj(objs):
    """
    查找置信度最高的对象

    Args:
        objs: 带 score 属性的目标对象列表。

    Returns:
        置信度最高的对象；列表为空时返回 None。
    """
    if not objs:
        return None

    highest_conf_obj = objs[0]
    for obj in objs:
        if obj.score > highest_conf_obj.score:
            highest_conf_obj = obj

    return highest_conf_obj

if __name__ == "__main__":
    # 显示模式，默认"hdmi",可以选择"hdmi"和"lcd"
    display_mode="lcd"
    # k230保持不变，k230d可调整为[640,360]
    rgb888p_size = [1920, 1080]

    if display_mode=="hdmi":
        display_size=[1920,1080]
    else:
        display_size=[800,480]

    # 设置模型路径和其他参数
    kmodel_path = "/sdcard/best.kmodel"
    # 其它参数
    confidence_threshold = 0.7
    anchor_len = None
    det_dim = 4
    anchors_path = None
    anchors = None
    anchors = None

    # 初始化PipeLine，用于图像处理流程
    pl = PipeLine(rgb888p_size=rgb888p_size, display_size=display_size, display_mode=display_mode)
    pl.create()  # 创建PipeLine实例
    # 初始化自定义检测实例
    yolo_det = YOLO26App(kmodel_path, model_input_size=[320, 320], anchors=anchors, confidence_threshold=confidence_threshold, rgb888p_size=rgb888p_size, display_size=display_size, debug_mode=0)
    yolo_det.config_preprocess()  # 配置预处理

    # 配置引脚
    fpioa = FPIOA()
    fpioa.set_function(11, FPIOA.UART2_TXD)
    fpioa.set_function(12, FPIOA.UART2_RXD)

    # 初始化UART2，波特率115200，8位数据位，无校验，1位停止位
    uart = UART(UART.UART2, baudrate=115200, bits=UART.EIGHTBITS, parity=UART.PARITY_NONE, stop=UART.STOPBITS_ONE)

    try:
        while True:
            os.exitpoint()                      # 检查是否有退出信号
            with ScopedTiming("total",1):
                img = pl.get_frame()            # 获取当前帧数据
                res = yolo_det.run(img)         # 推理当前帧
                yolo_det.draw_result(pl, res)   # 绘制结果
                pl.show_image()                 # 显示结果

                for obj in res:
                    ID, score = obj[-2], obj[-1]
                    command = send_commands.get(ID)
                    # 只发送已定义了控制规则的类别，避免无效串口帧干扰下位机解析
                    if command != None:
                        uart.write(command)

                gc.collect()                    # 垃圾回收
    except Exception as e:
        print(e)   # 打印异常信息
    finally:
        uart.deinit()                           # 释放UART资源
        yolo_det.deinit()                       # 反初始化
        pl.destroy()                            # 销毁PipeLine实例
