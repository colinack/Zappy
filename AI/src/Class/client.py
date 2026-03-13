##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## client
##

import socket
import selectors
from Utils.check_format import is_two_numbers, is_single_number, str_clean
from collections import deque
import subprocess
from Utils.colors import Color

ACK = "ok"
NACK = "ko"
FIRST_ENTRY_MESSAGE = "WELCOME"

class Client:
    def __init__(self, ip, port, name) -> None:
        self.__ip = ip;
        self.__port = port;
        self.__team_name = name;
        self.__socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.__sel = selectors.DefaultSelector()
        self.__sel.register(self.__socket, selectors.EVENT_READ | selectors.EVENT_WRITE)
        self._buffer = ""
        self.__running = True
        self.__queue = deque()
        self.processes = []
        self.connect()

    def connect(self):
        self.socket.connect((self.__ip, self.__port))

    def disconnect(self):
        try:
            if self.selector and hasattr(self.selector, 'get_map') and self.selector.get_map():
                if self.socket in self.selector.get_map():
                    self.selector.unregister(self.socket)
        except (KeyError, ValueError):
            pass
        try:
            self.socket.close()
        except OSError:
            pass
        try:
            self.selector.close()
        except OSError:
            pass
        self.running = False

    def send(self, msg):
        self.queue.append(msg.strip())
        self.socket.sendall(msg.encode('utf-8'))
        # print("\n[DEBUG] Sending : '" + Color.MAGENTA + msg.strip() + Color.RESET + "'")

    def receive(self):
        try:
            str = self.socket.recv(1024).decode()
            if not str:
                return
            self._buffer += str
            # print("\n[DEBUG] Receiving : '" + Color.YELLOW + str.strip() + Color.RESET + "'")
        except OSError as e:
            print(f"[Receive] Socket error: {e}")

    def get_next_message(self):
        if '\n' in self._buffer:
            line, self._buffer = self._buffer.split('\n', 1)
            return str_clean(line)
        return None

    def first_check(self, team_name, child):
        self.receive()

        msg = self.get_next_message()
        if (msg != FIRST_ENTRY_MESSAGE):
            return False
        self.send(team_name + "\n")

        self.receive()

        client_nb = self.get_next_message()
        if client_nb and not is_single_number(client_nb):
            return False
        if client_nb is None or int(client_nb) < 0:
            print(f"No available slots in {team_name}")
            return False

        coords = self.get_next_message()
        if coords and not is_two_numbers(coords):
            return False
        x, y = map(int, coords.split())
        self.queue.clear()

        client_nb = int(client_nb)
        if not child:
            cmd = ["./bin/zappy_ai", "-p", str(self.port), "-n", self.team_name, "-h", str(self.ip), "-child"]
            for i in range(client_nb):
                proc = subprocess.Popen(cmd)
                self.processes.append(proc)
        return client_nb, x, y

# ----------------------------- Getters & Setters ---------------------------- #
    @property
    def ip(self):
        return self.__ip;
    @ip.setter
    def ip(self, value):
        if value:
            self.__ip = value

    @property
    def team_name(self):
        return self.__team_name;
    @team_name.setter
    def team_name(self, value):
        self.__team_name = value

    @property
    def port(self):
        return self.__port;
    @port.setter
    def port(self, value):
        if value:
            self.__port = value

    @property
    def socket(self):
        return self.__socket

    @property
    def selector(self):
        return self.__sel

    @property
    def running(self):
        return self.__running
    @running.setter
    def running(self, value):
        self.__running = value

    @property
    def queue(self):
        return self.__queue