-- GPIO控制与LED流水灯效果

-- 配置GPIO为输出模式
GPIO.SetMode(GPIO.PORT_E, GPIO.PIN_4, GPIO.MODE_OUTPUT_PP, GPIO.PULL_NONE)
GPIO.SetMode(GPIO.PORT_E, GPIO.PIN_9, GPIO.MODE_OUTPUT_PP, GPIO.PULL_NONE)

-- 初始状态
GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, GPIO.LOW)
GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, GPIO.LOW)

GUI.Clear(GUI.COLOR_BLACK)
GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.ShowString(10, 10, "LED流水灯效果控制", GUI.COLOR_WHITE, GUI.COLOR_BLACK)

local pattern = 0
local running = true

while App.OK() and running do
    -- 根据模式控制LED
    if pattern == 0 then
        -- 交替闪烁
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, GPIO.HIGH)
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, GPIO.LOW)
        GUI.ShowString(10, 50, "模式: 交替闪烁  ", GUI.COLOR_GREEN, GUI.COLOR_BLACK)
    elseif pattern == 1 then
        -- 同时闪烁
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, GPIO.HIGH)
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, GPIO.HIGH)
        GUI.ShowString(10, 50, "模式: 同时闪烁  ", GUI.COLOR_YELLOW, GUI.COLOR_BLACK)
    elseif pattern == 2 then
        -- 流水灯效果
        local time = os.time() % 2
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, time == 0 and GPIO.HIGH or GPIO.LOW)
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, time == 1 and GPIO.HIGH or GPIO.LOW)
        GUI.ShowString(10, 50, "模式: 流水灯效果", GUI.COLOR_CYAN, GUI.COLOR_BLACK)
    end
    
    -- 按键控制
    if Key.IsClicked(Key.UP) then
        pattern = (pattern + 1) % 3
        Beep.Once()
    elseif Key.IsClicked(Key.DOWN) then
        pattern = (pattern - 1) % 3
        Beep.Once()
    elseif Key.IsLongPressed(Key.ENTER) then
        running = false
        -- 关闭所有LED
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, GPIO.LOW)
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, GPIO.LOW)
        Beep.On(100, 50, 3)
    end
    
    App.Wait(500)
    
    -- 关闭LED（用于闪烁模式）
    if pattern < 2 then
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_4, GPIO.LOW)
        GPIO.Write(GPIO.PORT_E, GPIO.PIN_9, GPIO.LOW)
        App.Wait(500)
    end
end