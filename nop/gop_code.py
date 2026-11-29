# Gop toan bo ma nguon thanh nop/Nhom_7_Code.cpp. Chay tu thu muc goc repo: python3 nop/gop_code.py
import re
order_h = ['Utils.h', 'DataFile.h', 'AccountType.h', 'AccountTypeList.h', 'BankAccount.h',
           'BankAccountList.h', 'Menu.h', 'BankAccountManager.h']
order_c = ['AccountType.cpp', 'AccountTypeList.cpp', 'BankAccount.cpp', 'BankAccountList.cpp',
           'Menu.cpp', 'BankAccountManager.cpp', 'main.cpp']
head = open('nop/Nhom_7_Code.cpp', encoding='utf-8').read().split('\n// =====')[0]
out = [head]
for f in order_h + order_c:
    s = open(f, encoding='utf-8').read().lstrip('﻿')
    s = re.sub(r'^\s*#include\s+"[^"]+"\s*\n', '', s, flags=re.M)
    s = re.sub(r'^\s*#pragma once\s*\n', '', s, flags=re.M)
    out.append(f'\n// ===================== {f} =====================\n' + s.rstrip() + '\n')
open('nop/Nhom_7_Code.cpp', 'w', encoding='utf-8').write(''.join(out))
print('Da gop', len(order_h + order_c), 'file vao nop/Nhom_7_Code.cpp')
