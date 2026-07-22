-- simple_print.lua
-- 使用系统的API函数

print("Hello,I am lua!")

function foo()
    local i = 0
    local sum = 1
    while i <= 10 do
        sum = sum * 2
        i = i + 1
    end
    return sum
end

print("sum =", foo())
print("and sum = 2^11 =", 2 ^ 11)
print("exp(200) =", math.exp(200))

-- 现在在LCD中显示数据
GUI.SetFontSize(GUI.FONT_SIZE_16)
GUI.SetFillMode(GUI.FILL_COVER)
GUI.Clear(GUI.COLOR_BLACK)
GUI.ShowString(10, 10, "正在打印数据", GUI.COLOR_GREEN, GUI.COLOR_BLACK)
GUI.ShowString(10, 30, "查看串口输出", GUI.COLOR_WHITE, GUI.COLOR_BLACK)