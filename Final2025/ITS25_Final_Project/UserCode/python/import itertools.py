import itertools
import random

def generate_random_string():
    # 固定部分
    first_char = 'x'
    last_char = 'y'
    
    # 数字和字母
    digits = ['1', '2', '3', '4', '5', '6']
    letter_positions = {
        0: 'a',  # 第8位
        1: 'b',  # 第9位
        2: 'c',  # 第10位
        3: 'd',  # 第11位
        4: 'e',  # 第12位
        5: 'f'   # 第13位
    }
    
    # 随机生成第二至第七位（1-6的全排列）
    part1 = random.sample(digits, 6)
    part1_str = ''.join(part1)
    
    # 随机选择字母位置（0-5，对应第8位到第13位）
    letter_pos = random.randint(0, 5)
    letter = letter_positions[letter_pos]
    
    # 剩余5个数字（从1-6中选，排除已选字母位置）
    remaining_digits = random.sample(digits, 5)
    
    # 构建第八至第十三位
    part2 = remaining_digits.copy()
    part2.insert(letter_pos, letter)  # 插入字母
    part2_str = ''.join(part2)
    
    # 拼接完整字符串
    full_string = first_char + part1_str + part2_str + last_char
    return full_string

# 生成N个随机样本
N = 10  # 可以改成任意数量
for _ in range(N):
    print(generate_random_string())