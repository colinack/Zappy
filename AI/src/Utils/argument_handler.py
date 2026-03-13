##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## argument_handler
##

import argparse

def print_help():
    print("USAGE: ./zappy_ai -p port -n name -h machine")

def exit_with_help_message(return_value):
    print_help()
    exit(return_value)

def argument_handler(argv) -> argparse.Namespace:
    for arg in argv:
        if arg == "-help":
            exit_with_help_message(0)

    parser = argparse.ArgumentParser()
    parser = argparse.ArgumentParser(add_help=False)

    parser.add_argument('-p', required=True, type=int, dest="_port")
    parser.add_argument('-n', required=True, dest="_name")
    parser.add_argument('-h', default="localhost", dest="_ip")
    parser.add_argument('-child', action='store_true', dest="_child")
    parser.add_argument('-food', action='store_true', dest="_food")
    return parser.parse_args(argv)