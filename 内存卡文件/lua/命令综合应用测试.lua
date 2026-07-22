-- 命令综合应用测试.lua
print("=== 命令综合应用测试 ===")

-- 定义一个高效的命令处理函数
local function process_commands()
    local processed = 0
    
    -- 处理字符串命令
    while StringCmd.Check() do
        local cmd_data = StringCmd.Read()
        if cmd_data then
            processed = processed + 1
            local comx = cmd_data[1]
            local command = cmd_data[2]
            
            print(string.format("处理字符串命令[%d]: %s (端口: %d)", processed, command, comx))
            
            -- 根据命令类型执行不同操作
            if command == "set_value" and #cmd_data >= 4 then
                local param1 = cmd_data[3]  -- 名称 (字符串)
                local param2 = cmd_data[4]  -- 值 (自动识别类型)
                print(string.format("  设置 %s = %s (%s)", param1, tostring(param2), type(param2)))
                
            elseif command == "calculate" and #cmd_data >= 5 then
                local a = cmd_data[3]  -- 数值
                local b = cmd_data[4]  -- 数值  
                local op = cmd_data[5] -- 操作符 (字符串)
                
                local result
                if op == "+" then result = a + b
                elseif op == "-" then result = a - b
                elseif op == "*" then result = a * b
                elseif op == "/" and b ~= 0 then result = a / b
                else result = "无效操作"
                end
                
                print(string.format("  计算: %s %s %s = %s", tostring(a), op, tostring(b), tostring(result)))
                
            elseif command == "control" and #cmd_data >= 4 then
                local device = cmd_data[3]  -- 设备名 (字符串)
                local state = cmd_data[4]   -- 状态 (布尔值)
                
                print(string.format("  控制设备 %s: %s", device, state and "开启" or "关闭"))
            end
            
            print("  参数详情:")
            for i = 3, #cmd_data do
                local param = cmd_data[i]
                print(string.format("    参数%d: %s (%s)", i-2, tostring(param), type(param)))
            end
        end
    end
    
    -- 处理HEX命令
    while HexCmd.Check() do
        local hex_data = HexCmd.Read()
        if hex_data then
            processed = processed + 1
            local comx = hex_data[1]
            local cmd_id = hex_data[2]
            local func_id = hex_data[3]
            
            print(string.format("处理HEX命令[%d]: ID=0x%02X, Func=0x%02X (端口: %d)", 
                  processed, cmd_id, func_id, comx))
            
            -- 模拟HEX命令处理
            if cmd_id == 0x10 then
                print("  系统数据请求命令")
            elseif cmd_id == 0x20 then
                print("  设备控制命令") 
            elseif cmd_id == 0x30 then
                print("  系统配置命令")
            end
            
            if #hex_data > 3 then
                io.write("  数据: ")
                for i = 4, #hex_data do
                    io.write(string.format("0x%02X ", hex_data[i]))
                end
                io.write("\n")
            end
        end
    end
    
    return processed
end

while true do
    -- 发送一系列测试命令
    print("\n1. 发送测试命令序列:")
    local test_commands = {
        {"set_value", "temperature", "25.5"},
        {"set_value", "enabled", "true"},
        {"set_value", "counter", "100"},
        {"calculate", "15", "3", "+"},
        {"calculate", "10.5", "2", "*"},
        {"control", "motor", "on"},
        {"control", "led", "false"},
        {"invalid_command", "123", "hello"}
    }

    for i, cmd in ipairs(test_commands) do
        StringCmd.Send(UART.COM1, table.unpack(cmd))
        print(string.format("  发送命令 %d: %s", i, cmd[1]))
    end

    -- 发送HEX测试命令
    HexCmd.Send(UART.COM2, 0x10, 0x01, {0x01, 0x02, 0x03})
    HexCmd.Send(UART.COM2, 0x20, 0x02, {0xFF, 0x00})
    HexCmd.Send(UART.COM3, 0x30, 0x00, {})

    print("\n2. 处理所有命令:")
    local total_processed = process_commands()
    print(string.format("\n总共处理了 %d 个命令", total_processed))
    App.Wait(50)
end

print("\n=== 综合应用测试结束 ===")