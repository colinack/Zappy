##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## check_format
##

import re

def is_single_number(string):
    return re.fullmatch(r"\d+", string) is not None

def is_two_numbers(string):
    return re.fullmatch(r"\d+ \d+", string) is not None

def str_clean(string):
    string = string.strip(" \t\n\r")
    string = re.sub(r'\s+', ' ', string)
    return string.strip()