##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## ressources
##

from Utils.colors import Color
from collections import Counter

class Stone:
    def __init__(self):
        self.__linemate = 0
        self.__deraumere = 0
        self.__sibur = 0
        self.__mendiane = 0
        self.__phiras = 0
        self.__thystame = 0

    def print_all(self):
        print("Stones :")
        print('\t' + Color.CYAN + "Linamate" + Color.RESET + ": ", self.linemate)
        print('\t' + Color.CYAN + "Deraumere" + Color.RESET + ": ", self.deraumere)
        print('\t' + Color.CYAN + "Sibur" + Color.RESET + ": ", self.sibur)
        print('\t' + Color.CYAN + "Mendiane" + Color.RESET + ": ", self.mendiane)
        print('\t' + Color.CYAN + "Phiras" + Color.RESET + ": ", self.phiras)
        print('\t' + Color.CYAN + "Thystame" + Color.RESET + ": ", self.thystame)

    @property
    def linemate(self):
        return self.__linemate
    @linemate.setter
    def linemate(self, value):
        self.__linemate = value
    @property
    def deraumere(self):
        return self.__deraumere
    @deraumere.setter
    def deraumere(self, value):
        self.__deraumere = value
    @property
    def sibur(self):
        return self.__sibur
    @sibur.setter
    def sibur(self, value):
        self.__sibur = value
    @property
    def mendiane(self):
        return self.__mendiane
    @mendiane.setter
    def mendiane(self, value):
        self.__mendiane = value
    @property
    def phiras(self):
        return self.__phiras
    @phiras.setter
    def phiras(self, value):
        self.__phiras = value
    @property
    def thystame(self):
        return self.__thystame
    @thystame.setter
    def thystame(self, value):
        self.__thystame = value

class Ressources:
    def __init__(self):
        self.__stones = Stone()
        self.__food = 10

    def set_from_dict(self, data: dict):
        self.stones.linemate = data.get("linemate", 0)
        self.stones.deraumere = data.get("deraumere", 0)
        self.stones.sibur = data.get("sibur", 0)
        self.stones.mendiane = data.get("mendiane", 0)
        self.stones.phiras = data.get("phiras", 0)
        self.stones.thystame = data.get("thystame", 0)
        self.food = data.get("food", 0)

    def remove_ressource(self, ress):
        if ress == "linemate" and self.stones.linemate > 0:
            self.stones.linemate -= 1
        if ress == "deraumere" and self.stones.deraumere > 0:
            self.stones.deraumere -= 1
        if ress == "sibur" and self.stones.sibur > 0:
            self.stones.sibur -= 1
        if ress == "mendiane" and self.stones.mendiane > 0:
            self.stones.mendiane -= 1
        if ress == "phiras" and self.stones.phiras > 0:
            self.stones.phiras -= 1
        if ress == "thystame" and self.stones.thystame > 0:
            self.stones.thystame -= 1
        if ress == "food" and self.food > 0:
            self.food -= 1

    def add_ressource(self, ress):
        if ress == "linemate" and self.stones.linemate > 0:
            self.stones.linemate += 1
        if ress == "deraumere" and self.stones.deraumere > 0:
            self.stones.deraumere += 1
        if ress == "sibur" and self.stones.sibur > 0:
            self.stones.sibur += 1
        if ress == "mendiane" and self.stones.mendiane > 0:
            self.stones.mendiane += 1
        if ress == "phiras" and self.stones.phiras > 0:
            self.stones.phiras += 1
        if ress == "thystame" and self.stones.thystame > 0:
            self.stones.thystame += 1
        if ress == "food" and self.food > 0:
            self.food += 1

    def to_vector(self):
        return [
            self.food,
            self.stones.linemate,
            self.stones.deraumere,
            self.stones.sibur,
            self.stones.mendiane,
            self.stones.phiras,
            self.stones.thystame
        ]

    def to_dict(self):
        return {
            "food": self.food,
            "linemate": self.stones.linemate,
            "deraumere": self.stones.deraumere,
            "sibur": self.stones.sibur,
            "mendiane": self.stones.mendiane,
            "phiras": self.stones.phiras,
            "thystame": self.stones.thystame
        }

    def print_all(self):
        self.stones.print_all()
        print("Others:")
        print('\t', Color.CYAN + "Food" + Color.RESET + ": ", self.food)

    @property
    def stones(self):
        return self.__stones
    @property
    def food(self):
        return self.__food
    @food.setter
    def food(self, value):
        self.__food = value

def get_actions_number(id):
    nb_vertical = 0
    nb_horizontal = 0
    rotation = False

    limit_y = 0             # Valeur max à droite
    limit_y_incr = 3        # Valeur à incrémenter pour passer à la ligne suivante
    while id > limit_y:
        limit_y += limit_y_incr # Incrément le nombre de case de la ligne suivante pour retrouver la limite max
        limit_y_incr += 2   # + 2 car chaque lignes ajoutent 2 cases
        nb_vertical += 1    # Incrémente le nombre d'action "avancer"

    nb_tile_x = (limit_y_incr - 2)
    mid_x = ((nb_tile_x + 1) * nb_vertical) / 2

    nb_horizontal = abs(mid_x - id)

    if mid_x != id:
        rotation = True
    actions = nb_vertical + nb_horizontal
    if rotation:
        actions += 1
    return actions

class Tile:
    def __init__(self, data: list = None, id = 0):
        self.__id = id
        self.__player = 0
        self.__ressources = Ressources()
        self.__distance = get_actions_number(self.id)

        if data is not None:
            self.set_from_list(data)

    def set_from_list(self, data: list):
        counts = Counter(data)
        self.__player = counts.get("player", 0)
        self.__ressources.food = counts.get("food", 0)
        self.__ressources.stones.linemate = counts.get("linemate", 0)
        self.__ressources.stones.deraumere = counts.get("deraumere", 0)
        self.__ressources.stones.sibur = counts.get("sibur", 0)
        self.__ressources.stones.mendiane = counts.get("mendiane", 0)
        self.__ressources.stones.phiras = counts.get("phiras", 0)
        self.__ressources.stones.thystame = counts.get("thystame", 0)
        if self.id == 0 and self.player >= 1:
            self.player -= 1

    def to_vector(self):
        return [self.player] + self.ressources.to_vector()

    def to_dict(self):
        dict = self.ressources.to_dict()
        dict["player"] = self.player
        dict["id"] = self.id
        return dict

    def print_all(self):
        print('\n' + Color.BOLD + "Tile: " + Color.RED, self.id, Color.RESET)
        self.ressources.print_all()
        print('\t', Color.CYAN + "Player" + Color.RESET + ": ", self.player)

    @property
    def player(self):
        return self.__player
    @player.setter
    def player(self, value):
        self.__player = value
    @property
    def ressources(self):
        return self.__ressources

    @property
    def id(self):
        return self.__id
    @id.setter
    def id(self, value):
        self.__id = value

    @property
    def distance(self):
        return self.__distance
    @distance.setter
    def distance(self, value):
        self.__distance = value