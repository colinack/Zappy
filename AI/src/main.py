##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## main
##

import sys

from Class.core import Core
from Class.client import *
from Utils.argument_handler import argument_handler

def main():
    try:
        args = argument_handler(sys.argv[1:])
        core = Core(args._ip, args._port, args._name, args._child)
        try:
            core.run()
        finally:
            pass
            core.leave()
    except ConnectionRefusedError:
        print(f"Impossible to connect to: {args._ip}:{args._port}")
    except Exception as e:
        print(f"Error: {e}")

if __name__ == "__main__":
    main()