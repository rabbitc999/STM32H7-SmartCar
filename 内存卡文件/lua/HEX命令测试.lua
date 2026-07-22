-- HEX命令系统测试.lua
print("=== HEX命令系统测试 ===")

-- HEX测试用例
local hex_test_cases = {
    {
        name = "普通数据命令",
        command_id = 0x10,
        func_id = 0x01,
        data = {0x01, 0x02, 0x03, 0x04}
    },
    {
        name = "无数据命令", 
        command_id = 0x20,
        func_id = 0x00,
        data = {}
    },
    {
        name = "大数据命令",
        command_id = 0x30,
        func_id = 0x02,
        data = {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA}
    },
    {
        name = "边界值命令",
        command_id = 0xFF,
        func_id = 0xFE,
        data = {0x00, 0xFF, 0x7F, 0x80}
    }
}

-- 发送HEX命令测试
while true do
    print("\n1. HEX命令发送测试:")
    for _, test_case in ipairs(hex_test_cases) do
        print(string.format("\n  %s:", test_case.name))
        print(string.format("    Command ID: 0x%02X, Func ID: 0x%02X", 
            test_case.command_id, test_case.func_id))
        print("    数据:", #test_case.data, "字节")
        
        if #test_case.data > 0 then
            io.write("    [")
            for i, byte in ipairs(test_case.data) do
                io.write(string.format("0x%02X", byte))
                if i < #test_case.data then io.write(", ") end
            end
            io.write("]\n")
        end
        
        local success = HexCmd.Send(UART.COM1, test_case.command_id, test_case.func_id, test_case.data)
        print("    发送:", success and "成功" or "失败")
    end

    -- 接收HEX命令测试
    print("\n2. HEX命令接收测试:")
    local hex_cmd = HexCmd.Read()
    if hex_cmd then
        print("  收到HEX命令:")
        print(string.format("    端口: %d", hex_cmd[1]))
        print(string.format("    命令ID: 0x%02X", hex_cmd[2]))
        print(string.format("    功能ID: 0x%02X", hex_cmd[3]))
        print(string.format("    数据长度: %d 字节", #hex_cmd - 3))
        
        if #hex_cmd > 3 then
            io.write("    数据: [")
            for i = 4, #hex_cmd do
                io.write(string.format("0x%02X", hex_cmd[i]))
                if i < #hex_cmd then io.write(", ") end
            end
            io.write("]\n")
        end
    else
        print("  无HEX命令")
    end
    App.Wait(1000)
end

print("\n=== HEX命令测试结束 ===")