# #!/bin/bash

# # 获取今天的日期字符串
# today_date=$(date +'%Y-%m-%d')
# # 获取今天对应的数字 1-7
# DAY=$(date +'%u')

# case $DAY in
#     1) echo "今天是 $today_date，星期一";;
#     2) echo "今天是 $today_date，星期二";;
#     3) echo "今天是 $today_date，星期三";;
#     4) echo "今天是 $today_date，星期四";;
#     5) echo "今天是 $today_date，星期五";;
#     6) echo "今天是 $today_date，星期六";;
#     7) echo "今天是 $today_date，星期日";;
# esac


#!/bin/bash

read -p "请输入一个日期 (例如 2026-11-17): " input_date

# 使用 date 命令将输入的日期转换为周几的数字 (1-7)
# 2>/dev/null 是为了屏蔽输入错误日期时的报错
DAY=$(date -d "$input_date" +%u 2>/dev/null)

# 检查日期是否合法（如果 DAY 为空，说明输入的日期格式不对）
if [ -z "$DAY" ]; then
    echo "输入错误：无法解析该日期，请检查格式是否为 YYYY-MM-DD"
    exit 1
fi

case $DAY in
    1) echo "$input_date 是星期一";;
    2) echo "$input_date 是星期二";;
    3) echo "$input_date 是星期三";;
    4) echo "$input_date 是星期四";;
    5) echo "$input_date 是星期五";;
    6) echo "$input_date 是星期六";;
    7) echo "$input_date 是星期日";; # 国际习惯周日是7
esac