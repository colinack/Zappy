##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## enums
##

from enum import Enum, auto
from .client import Client
import string

ALPHANUM = string.ascii_letters + string.digits

class Object(Enum):
    FOOD = auto();
    LINEMATE = auto();
    DERAUMERE = auto();
    SIBUR = auto();
    MENDIANE = auto();
    PHIRAS = auto();
    THYSTAME = auto();

class Command(Enum):
    FORWARD = auto()
    RIGHT = auto()
    LEFT = auto()
    LOOK = auto()
    INVENTORY = auto()
    BROADCAST = auto()
    CONNECT_NBR = auto()
    FORK = auto()
    EJECT = auto()
    TAKE = auto()
    SET = auto()
    INCANTATION = auto()

    ALPHANUM = string.ascii_letters + string.digits  # A-Z a-z 0-9

    def execute(self, client: Client, text: str = "", obj: Object = None, team_name = ""):
        cmd = self.name.capitalize()
        if self.value == 6:
            if team_name == "":
                cmd = cmd + " " + text + "\n"
            else:
                # cmd = cmd + " " + caesar_encrypt(text, team_name) + "\n"
                cmd = cmd + " " + text + "\n"
        elif self.value == 10 or self.value == 11:
            if obj is not None:
                cmd = cmd + ' ' + obj.name.lower() + "\n"
            else:
                return
        else:
            cmd = cmd + "\n"
        client.send(cmd)

def caesar_encrypt(text, key):
    shift = sum(ord(c) for c in key) % len(ALPHANUM)
    return ''.join(
        ALPHANUM[(ALPHANUM.index(c) + shift) % len(ALPHANUM)] if c in ALPHANUM else c
        for c in text
    )

def caesar_decrypt(text, key):
    shift = sum(ord(c) for c in key) % len(ALPHANUM)
    return ''.join(
        ALPHANUM[(ALPHANUM.index(c) - shift) % len(ALPHANUM)] if c in ALPHANUM else c
        for c in text
    )