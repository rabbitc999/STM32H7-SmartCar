-- 命令系统类型识别测试.lua
print("=== 命令系统类型识别测试 ===")

-- 测试各种类型识别
local test_cases = {
    {
        name = "整数测试",
        command = "type_test_int",
        params = {"123", "-456", "0", "999999"}
    },
    {
        name = "浮点数测试", 
        command = "type_test_float",
        params = {"123.45", "-67.89", "0.0", "1.23e-4", "-5.6e+3"}
    },
    {
        name = "布尔值测试",
        command = "type_test_bool", 
        params = {"true", "false", "1", "0", "on", "off", "TRUE", "FALSE"}
    },
    {
        name = "十六进制测试",
        command = "type_test_hex",
        params = {"0x123", "0xFF", "0x1A", "0x0"}
    },
    {
        name = "混合类型测试",
        command = "type_test_mixed",
        params = {"123", "45.67", "true", "hello world", "0x1F", "false", "-89.1"}
    },
    {
        name = "字符串测试",
        command = "type_test_string",
        params = {"", "123abc", "true123", "45.67.89", "hello123"}
    }
}

for _, test_case in ipairs(test_cases) do
    print(string.format("\n%s: %s", test_case.name, test_case.command))
    
    -- 发送测试命令
    local params = {test_case.command}
    for _, param in ipairs(test_case.params) do
        table.insert(params, param)
    end
    
    StringCmd.Send(UART.COM1, table.unpack(params))
    
    -- 等待命令处理完成，然后读取
    -- 在实际系统中，这里可能需要等待处理完成或使用回调
    print("  命令已发送，等待处理...")
    
    -- 短暂等待处理时间
    App.Wait(1000)
    
    -- 尝试读取命令
    local cmd_data = StringCmd.ReadWithTypes()
    if cmd_data then
        local comx = cmd_data[1]
        local command = cmd_data[2]
        local params = cmd_data[3]
        local types = cmd_data[4]
        
        print(string.format("  端口: %d, 命令: %s", comx, command))
        print("  参数转换:")
        for i = 1, #params do
            local param = params[i]
            local param_type = types[i]
            print(string.format("    参数%d: %-15s -> %-10s (%s)", 
                i, tostring(test_case.params[i]), tostring(param), param_type))
        end
    else
        print("  没有命令数据")
    end
    App.Wait(1000)
end

print("\n=== 类型识别测试完成 ===")