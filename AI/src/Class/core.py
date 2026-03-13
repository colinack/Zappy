##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## core
##

from .client import Client
from .logic import Logic
from .enums import *

import selectors
import threading
import subprocess
import signal
import sys

class Core:
    def __init__(self, ip, port, name, child) -> None:
        self.__client = Client(ip, port, name)
        self.__logic = Logic(self.client, child)
        self.__child = child
        signal.signal(signal.SIGINT, self.handle_sigint)

    def handle_sigint(self, signum, frame):
        self.leave()
        if hasattr(self.client, 'selector') and self.client.selector:
            self.client.selector.close()
        if hasattr(self.client, 'socket') and self.client.socket:
            self.client.socket.close()
        sys.exit(0)

    def leave(self):
        self.client.disconnect()
        for proc in self.client.processes:
            proc.terminate()
            try:
                proc.wait(timeout=2)
            except subprocess.TimeoutExpired:
                proc.kill()

    def check_server(self):
        result = self.client.first_check(self.client.team_name, self.child)
        if (not result):
            raise ValueError("First checking failed.")

    def loop(self):
        while(self.client.running):
            for _, events in self.client.selector.select(1):
                if events & selectors.EVENT_READ:
                    self.client.receive()
                # if events & selectors.EVENT_WRITE:
                #     pass

    def launch_network(self):
        self.loop()

    def launch_logic(self):
        self.logic.run()

    def run(self):
        try:
            self.check_server()
            t1 = threading.Thread(target=self.launch_network, daemon=True)
            t1.start()
            self.launch_logic()
            t1.join(timeout=2)
        except KeyboardInterrupt:
            print("User interruption")
        except Exception as e:
            print(f"Error: {e}")
        finally:
            self.leave()

# ----------------------------- Setters & Getters ---------------------------- #

    @property
    def client(self):
        return self.__client

    @property
    def logic(self):
        return self.__logic

    @property
    def child(self):
        return self.__child;
    @child.setter
    def child(self, value):
        self.__child = value