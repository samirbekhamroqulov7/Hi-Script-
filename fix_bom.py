#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Скрипт для правильного удаления UTF-8 BOM из файлов C++/CLI
Проверяет наличие BOM перед удалением
"""

import os
import sys

def remove_bom_if_present(filepath):
    """Удаляет BOM только если он присутствует"""
    try:
        with open(filepath, 'rb') as f:
            content = f.read()

        # Проверяем наличие UTF-8 BOM (EF BB BF)
        if content.startswith(b'\xef\xbb\xbf'):
            # Удаляем BOM
            content_without_bom = content[3:]
            with open(filepath, 'wb') as f:
                f.write(content_without_bom)
            return True
        return False
    except Exception as e:
        print(f"Ошибка при обработке {filepath}: {e}")
        return False

def find_and_fix_files(root_dir):
    """Находит все .h и .cpp файлы и удаляет BOM"""
    fixed_count = 0
    checked_count = 0

    for dirpath, dirnames, filenames in os.walk(root_dir):
        for filename in filenames:
            if filename.endswith(('.h', '.cpp')):
                filepath = os.path.join(dirpath, filename)
                checked_count += 1
                if remove_bom_if_present(filepath):
                    print(f"Удален BOM: {filepath}")
                    fixed_count += 1

    print(f"\nПроверено файлов: {checked_count}")
    print(f"Исправлено файлов: {fixed_count}")

if __name__ == '__main__':
    root = '/c/Projects/Hi_Script_phase1_delivery/HiScript'
    if len(sys.argv) > 1:
        root = sys.argv[1]

    print(f"Сканирование директории: {root}")
    find_and_fix_files(root)
