-- 命令系统基础功能测试.lua
print("=== 命令系统基础功能测试 ===")

while true do
    -- 测试1: 命令缓冲区检查
    print("\n1. 命令缓冲区检查:")
    print("字符串命令检查:", StringCmd.Check() and "有数据" or "无数据")
    print("HEX命令检查:", HexCmd.Check() and "有数据" or "无数据")

    -- 测试2: 读取命令（如果有的话）
    print("\n2. 读取字符串命令:")
    local string_cmd = StringCmd.Read()
    if string_cmd then
        print("命令数据:", #string_cmd, "个元素")
        for i, v in ipairs(string_cmd) do
            print(string.format("  [%d]: %s (%s)", i, tostring(v), type(v)))
        end
    else
        print("  无字符串命令")
    end

    print("\n3. 读取HEX命令:")
    local hex_cmd = HexCmd.Read()
    if hex_cmd then
        print("HEX命令数据:", #hex_cmd, "个元素")
        for i, v in ipairs(hex_cmd) do
            print(string.format("  [%d]: %s (%s)", i, tostring(v), type(v)))
        end
    else
        print("  无HEX命令")
    end

    -- 测试3: 发送测试命令
    print("\n4. 发送测试命令:")
    local success1 = StringCmd.Send(UART.COM1, "test_cmd", "123", "45.67", "true", "hello", "0xFF", "false")
    local success2 = HexCmd.Send(UART.COM2, 0x10, 0x01, {0x01, 0x02, 0x03, 0x04})

    print("字符串命令发送:", success1 and "成功" or "失败")
    print("HEX命令发送:", success2 and "成功" or "失败")

    App.Wait(20)
end

print("\n=== 基础功能测试完成 ===")