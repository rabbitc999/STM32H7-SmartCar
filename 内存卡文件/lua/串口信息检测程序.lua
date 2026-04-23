-- serial_monitor.lua
-- 串口信息检测程序
-- 实时监控COM1串口接收到的数据

-- 初始化显示
GUI.Clear(GUI.COLOR_BLACK)
GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.SetFillMode(GUI.FILL_COVER)

-- 显示标题
GUI.ShowString(10, 10, "串口监控器", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
GUI.ShowString(10, 30, "监控COM1端口", GUI.COLOR_CYAN, GUI.COLOR_BLACK)
GUI.ShowString(10, 50, "按MODE键退出", GUI.COLOR_YELLOW, GUI.COLOR_BLACK)

-- 绘制分隔线
GUI.DrawLine(0, 75, GUI.WIDTH, 75, GUI.COLOR_GRAY)

-- 数据缓冲区
local data_buffer = {}
local max_lines = 5
local line_height = 18
local start_y = 85
local last_data = ""
local data_count = 0

-- 主循环
while App.OK() do
    -- 检查退出按键
    if Key.IsClicked(Key.ENTER) then
        break
    end
    
    -- 读取串口数据（使用UART模块）
    local success, current_data = UART.GetString(UART.COM1)
    
    -- 如果有新数据且与上次不同
    if success and current_data and current_data ~= "" then
        -- 清空串口缓冲区
        UART.Clear(UART.COM1)
        
        -- 更新最后数据
        last_data = current_data
        data_count = data_count + 1
        
        -- 添加到缓冲区
        table.insert(data_buffer, {
            text = current_data,
            time = os.time(),
            count = data_count
        })
        
        -- 限制缓冲区大小
        if #data_buffer > max_lines then
            table.remove(data_buffer, 1)
        end
        
        -- 蜂鸣提示新数据
        Beep.Once()
        
        -- 清空数据显示区域
        GUI.Fill(0, start_y - 5, GUI.WIDTH, GUI.HEIGHT, GUI.COLOR_BLACK)
        
        -- 重新绘制分隔线
        GUI.DrawLine(0, 75, GUI.WIDTH, 75, GUI.COLOR_GRAY)
        
        -- 显示数据
        for i, data in ipairs(data_buffer) do
            local y = start_y + (i - 1) * line_height
            
            -- 显示序号
            GUI.ShowString(5, y, "#" .. data.count, GUI.COLOR_GREEN, GUI.COLOR_BLACK)
            
            -- 显示数据内容（截断过长的数据）
            local display_text = data.text
            if string.len(display_text) > 20 then
                display_text = string.sub(display_text, 1, 20) .. "..."
            end
            
            -- 根据数据类型设置不同颜色
            local text_color = GUI.COLOR_WHITE
            if string.find(data.text, "error") or string.find(data.text, "ERROR") then
                text_color = GUI.COLOR_RED
            elseif string.find(data.text, "warn") or string.find(data.text, "WARN") then
                text_color = GUI.COLOR_YELLOW
            elseif string.find(data.text, "ok") or string.find(data.text, "OK") then
                text_color = GUI.COLOR_GREEN
            end
            
            GUI.ShowString(45, y, display_text, text_color, GUI.COLOR_BLACK)
        end
        
        -- 显示统计信息
        GUI.ShowString(10, GUI.HEIGHT - 25, "总计: " .. data_count .. " 条", GUI.COLOR_CYAN, GUI.COLOR_BLACK)
        GUI.ShowString(150, GUI.HEIGHT - 25, "最新: " .. string.sub(last_data, 1, 8), GUI.COLOR_WHITE, GUI.COLOR_BLACK)
    end
    
    -- 检测双击清除缓冲区
    if Key.IsDoubleClicked(Key.ENTER) then
        data_buffer = {}
        data_count = 0
        last_data = ""
        GUI.Fill(0, start_y - 5, GUI.WIDTH, GUI.HEIGHT, GUI.COLOR_BLACK)
        GUI.DrawLine(0, 75, GUI.WIDTH, 75, GUI.COLOR_GRAY)
        GUI.ShowString(10, 120, "缓冲区已清空", GUI.COLOR_YELLOW, GUI.COLOR_BLACK)
        Beep.On(100, 50, 2)
        App.Wait(1000)
        GUI.Fill(0, 120, GUI.WIDTH, 140, GUI.COLOR_BLACK)
    end
    
    -- 短暂延迟
    App.Wait(10)
end

-- 退出程序
GUI.Clear(GUI.COLOR_BLACK)
GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.ShowString(10, 10, "串口监控已停止", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
GUI.ShowString(10, 30, "共接收 " .. data_count .. " 条数据", GUI.COLOR_GREEN, GUI.COLOR_BLACK)
Beep.On(200, 100, 2)