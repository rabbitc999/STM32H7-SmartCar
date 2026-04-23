-- 陀螺仪数据显示程序（基于IMU模块）

GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.SetFillMode(GUI.FILL_COVER)
GUI.Clear(GUI.COLOR_BLACK)

GUI.ShowString(10, 10, "IMU数据显示面板", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
GUI.ShowString(10, 30, "按ENTER键退出", GUI.COLOR_YELLOW, GUI.COLOR_BLACK)

while App.OK() do
    -- 读取IMU数据（基于IMU模块）
    local roll, pitch, yaw = IMU.GetEulerAngle()
    
    -- 清除数据区域
    GUI.Fill(10, 60, 200, 130, GUI.COLOR_BLACK)
    
    -- 显示数据
    GUI.ShowString(10, 60, "横滚: ", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    GUI.ShowFloatNumber(70, 60, roll, 3, 2, GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    
    GUI.ShowString(10, 85, "俯仰: ", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    GUI.ShowFloatNumber(70, 85, pitch, 3, 2, GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    
    GUI.ShowString(10, 110, "偏航: ", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    GUI.ShowFloatNumber(70, 110, yaw, 3, 2, GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    
    -- 检测退出按键
    if Key.IsClicked(Key.ENTER) then
        break
    end
    
    -- 短暂延迟
    App.Wait(200)
end

GUI.ShowString(10, 190, "数据采集结束", GUI.COLOR_RED, GUI.COLOR_BLACK)
Beep.On(200, 100, 2)