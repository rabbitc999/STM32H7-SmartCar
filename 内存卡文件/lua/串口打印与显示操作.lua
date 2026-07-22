-- example.lua
-- 示例程序 - 使用系统自带print函数

-- 设置LCD显示
GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.SetFillMode(GUI.FILL_COVER)
GUI.Clear(GUI.COLOR_BLACK)

GUI.ShowString(10, 10, "Hello,I am lua!", GUI.COLOR_WHITE, GUI.COLOR_BLACK)
GUI.ShowString(10, 30, "请去串口查看运行内容", GUI.COLOR_WHITE, GUI.COLOR_BLACK)

function foo()
    local i = 0
    local sum = 1
    while i <= 10 do
        sum = sum * 2
        i = i + 1
    end
    return sum
end

-- 直接使用系统自带的print函数
print("sum =", foo())
print("and sum = 2^11 =", 2 ^ 11)
print("exp(200) =", math.exp(200))

-- 显示完成信息
GUI.ShowString(10, 50, "数据发送完成", GUI.COLOR_GREEN, GUI.COLOR_BLACK)
Beep.Once()  -- 使用Beep模块