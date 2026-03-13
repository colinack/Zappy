##
## EPITECH PROJECT, 2025
## Zappy
## File description:
## algo
##

from .client import Client, ACK, NACK
from .ressources import Tile, Ressources, Stone, get_actions_number
from .enums import Command, Enum, auto, Object, caesar_decrypt
from Utils.colors import Color
from time import sleep
import re
import random
import subprocess

INCANTATION_READY = "READY"
elevation_requirements = {
    "2": {"players": 1, "linemate": 1, "deraumere": 0, "sibur": 0, "mendiane": 0, "phiras": 0, "thystame": 0},
    "3": {"players": 2, "linemate": 1, "deraumere": 1, "sibur": 1, "mendiane": 0, "phiras": 0, "thystame": 0},
    "4": {"players": 2, "linemate": 2, "deraumere": 0, "sibur": 1, "mendiane": 0, "phiras": 2, "thystame": 0},
    "5": {"players": 4, "linemate": 1, "deraumere": 1, "sibur": 2, "mendiane": 0, "phiras": 1, "thystame": 0},
    "6": {"players": 4, "linemate": 1, "deraumere": 2, "sibur": 1, "mendiane": 3, "phiras": 0, "thystame": 0},
    "7": {"players": 6, "linemate": 1, "deraumere": 2, "sibur": 3, "mendiane": 0, "phiras": 1, "thystame": 0},
    "8": {"players": 6, "linemate": 2, "deraumere": 2, "sibur": 2, "mendiane": 2, "phiras": 2, "thystame": 1},
}

MAX_STONES = {"linemate": 10, "deraumere": 10, "sibur": 12, "mendiane": 7, "phiras": 8, "thystame": 2}

stones_rarities = {
    "food": 0.5,
    "linemate": 0.3,
    "deraumere": 0.15,
    "sibur": 0.1,
    "mendiane": 0.1,
    "phiras": 0.08,
    "thystame": 0.05
}
objects = {
    "food": Object.FOOD,
    "linemate": Object.LINEMATE,
    "deraumere": Object.DERAUMERE,
    "sibur": Object.SIBUR,
    "mendiane": Object.MENDIANE,
    "phiras": Object.PHIRAS,
    "thystame": Object.THYSTAME,
}

stone_types = ["linemate", "deraumere", "sibur", "mendiane", "phiras", "thystame"]
MOVEMENT_SEQUENCES = {
    0: [],  # Pas de mouvement
    1: [Command.FORWARD, Command.LEFT, Command.FORWARD],
    2: [Command.FORWARD],
    3: [Command.FORWARD, Command.RIGHT, Command.FORWARD],

    4: [Command.FORWARD, Command.FORWARD, Command.LEFT, Command.FORWARD, Command.FORWARD],
    5: [Command.FORWARD, Command.FORWARD, Command.LEFT, Command.FORWARD],
    6: [Command.FORWARD, Command.FORWARD],
    7: [Command.FORWARD, Command.FORWARD, Command.RIGHT, Command.FORWARD],
    8: [Command.FORWARD, Command.FORWARD, Command.RIGHT, Command.FORWARD, Command.FORWARD],

    9: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.LEFT, Command.FORWARD, Command.FORWARD, Command.FORWARD],
    10: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.LEFT, Command.FORWARD, Command.FORWARD],
    11: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.LEFT, Command.FORWARD],
    12: [Command.FORWARD, Command.FORWARD, Command.FORWARD],
    13: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.RIGHT, Command.FORWARD],
    14: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.RIGHT, Command.FORWARD, Command.FORWARD],
    15: [Command.FORWARD, Command.FORWARD, Command.FORWARD, Command.RIGHT, Command.FORWARD, Command.FORWARD, Command.FORWARD],
}

RANDOM_MOVEMENTS = [Command.FORWARD, Command.LEFT, Command.RIGHT]

class State(Enum):
    NOT_UPDATED = auto(),
    PENDING = auto(),
    UPDATED = auto(),

READY_RECURRENCE = 1
ENTITY_GOAL = 6
MOVEMENT_INVENTORY_UPD = 15

class Logic:
    def __init__(self, client: Client, child):
        self.direction = Command.RIGHT if random.randint(0, 1) == 0 else Command.LEFT
        self.__inventory = Ressources()
        self.__shared_inventory = Stone()
        self.__tiles = []
        self.__client = client
        self.__inventory_state = State.NOT_UPDATED
        self.__look_state = State.NOT_UPDATED
        self.__actual_level = 1
        self.__commands_handle = {
            "Forward": self.forward_handle,
            "Right": self.right_handle,
            "Left": self.left_handle,
            "Look": self.look_handle,
            "Inventory": self.inventory_handle,
            "Connect_nbr": self.connect_nbr_handle,
            "Fork": self.fork_handle,
            "Eject": self.eject_handle,
            "Take": self.take_handle,
            "Set": self.set_handle,
            "Incantation": self.incantation_handle,
        }

        self.__child = child
        self.__player_nb = 1
        self.incantation_mode = False
        self.rotation_count = 0
        self.prev_cmd = ""
        self.movement_count = 0

        self.ready = False

        if not self.child:
            self.entity_count = 1
            self.entity_goal = ENTITY_GOAL
            self.ready_cooldown = READY_RECURRENCE
            self.incantating = False
            self.cmd_repeat = 0
            self.ready_entity = 0
            self.call = False
            self.fork_latence = 15

    def treat_command(self, response = None):
        if response is None:
            response = self.client.get_next_message()
        if response is None:
            return
        if response == "dead":                              # Si mort
            self.dead_handle(response)
        elif response.startswith("message"):                  # Si reçoit un broadcast
            self.message_handle(response)
        elif response == "Elevation underway":
            self.incantation_skip_msg()
        elif (self.client.queue):                           # Gère la réponse avec une commandee
            last_command = self.client.queue.popleft().strip()      # A boucler pour être plus efficace
            parts = last_command.split(" ", 1)
            cmd = parts[0]
            object = parts[1] if len(parts) > 1 else None
            if cmd in self.commands_handle:
                self.commands_handle[cmd](response, object)
            # if not self.child:
            #     print(Color.RED + "[TREATING]" + Color.RESET + ": '" + Color.MAGENTA + last_command + Color.RESET + "' with the response '" + Color.YELLOW + response + Color.RESET + "'")
            # if self.child:
            #     print(Color.RED + "[TREATING]" + Color.RESET + ": '" + Color.MAGENTA + last_command + Color.RESET + "' with the response '" + Color.YELLOW + response + Color.RESET + "'")

    def tile_value(self, tile: Tile):
        tile_value = 0
        food_value = 0
        stones_value = 0
        distance_value = 0
        player_value = 0

        food_value = (tile.ressources.food * 20) * (1 + (2.5 / (self.inventory.food + 1)))

        for stone_type in stone_types:
            quantity_on_tile = getattr(tile.ressources.stones, stone_type)

            rarity = stones_rarities[stone_type]
            M_rarity = 1 / rarity

            owned_stones = getattr(self.shared_inventory, stone_type)
            if owned_stones >= MAX_STONES[stone_type]:
                M_incantation = 0
            else:
                M_incantation = 1

            stone_value = quantity_on_tile * M_rarity * M_incantation
            stones_value += stone_value

        required_actions = get_actions_number(tile.id)
        distance_value = 1 + (required_actions / 2)
        player_value = 0 if tile.player > 1 else 1

        if required_actions == 0:
            tile_value = (food_value + stones_value) * player_value * 10
        else:
            tile_value = (food_value + stones_value) * player_value * distance_value
        # tile.print_all()
        # print("food_value:", food_value)
        # print("stones_value:", stones_value)
        # print("distance_value:", distance_value)
        # print("player_value:", player_value)
        # print("tile_value:", tile_value)
        return tile_value

    def get_best_tile(self):
        tile_requirement_value = 0.1
        saved_tile = Tile()
        saved_value = 0

        if not self.__tiles:
            return None
        # print("\n\nAll tiles:")
        for tile in self.__tiles:
            value = self.tile_value(tile)
            if (value > saved_value):
                saved_tile = tile
                saved_value = value
        #     tile.print_all()
        #     print("Value: ", value)
        # print("\n")
        if (saved_value < tile_requirement_value):
            return None
        # print("Chose:", saved_tile.id)
        return saved_tile

    def get_best_item(self, tile):
        element = "food"
        saved_value = 0
        if self.inventory.food >= 100:
            return
        if tile.ressources.food > 0:
            Command.TAKE.execute(self.client, obj=objects["food"])

        # tile.print_all()
        for stone_type in stone_types:
            if getattr(tile.ressources.stones, stone_type) <= 0:
                continue
            rarity = stones_rarities[stone_type]
            M_rarity = 1 / rarity

            owned_stones = getattr(self.shared_inventory, stone_type)
            if owned_stones >= MAX_STONES[stone_type]:
                M_incantation = 0
            else:
                M_incantation = 1

            stone_value = M_rarity * M_incantation
            # print("M_rarity", M_rarity)
            # print("M_incantation", M_incantation)
            # print(stone_type, stone_value)
            if stone_value > saved_value:
                saved_value = stone_value
                element = stone_type
                # print("chose:", stone_type)
            # print("M_rarity:", M_rarity)
            # print("M_incantation:", M_incantation)
            # print(stone_type, stone_value)
        Command.TAKE.execute(self.client, obj=objects[element])

    def directing_to_tile(self, tile):
        # if self.child:
        #     print("Directing to tile.")
        id = tile.id
        if id == 0:
            self.get_best_item(tile)
        if id in MOVEMENT_SEQUENCES:
            for command in MOVEMENT_SEQUENCES[id]:
                command.execute(self.client)
        else:
            for i in range(2):
                Command.FORWARD.execute(self.client)

    def is_ressources_enough(self):
        requirements = elevation_requirements[str(self.actual_level + 1)]
        complete = 0
        # print("Is ressources enough ?")
        for stone_type in stone_types:
            owned_stones = getattr(self.shared_inventory, stone_type)
            if owned_stones >= requirements[stone_type]:
                complete += 1
            # print("stone_type:", stone_type)
            # print("owned_stones:", owned_stones)
            # print("requirements[stone_type]:", requirements[stone_type])
        if complete >= 6:
            return True
        return False

    def is_stones_enough_on_tile(self, tile, requirements):
        # print("\nIs stones enough on tile ?")
        for stone_type in stone_types:
            owned_stones = getattr(tile.ressources.stones, stone_type)
            # print("\tstone_type:", stone_type)
            # print("\towned_stones:", owned_stones)
            # print("\trequirements[stone_type]:", requirements[stone_type])
            if owned_stones < requirements[stone_type]:
                return False
        return True

    def is_players_enough_on_tile(self, tile, requirements):
        # print("Is player enough in tile ?")
        # print("tile.player + 1:", str(tile.player + 1))
        # print("requirements[\"players\"]:", str(requirements["players"]))
        # print("self.entity_count:", self.entity_count)
        if tile.player + 1 >= requirements["players"] and tile.player + 1 >= self.entity_count:
            return True
        return False

    def drop_missing_stones(self, tile, requirements):
        for stone_type in stone_types:
            # stone_on_tile = getattr(tile.ressources.stones, stone_type)
            # stone_in_inventory = getattr(self.inventory.stones, stone_type)
            # # print("stone_type:", stone_type)
            # # print("\tstone_in_inventory:", stone_in_inventory)
            # # print("\tstone_on_tile:", stone_on_tile)
            # # print("\trequirements[stone_type]:", requirements[stone_type])
            # if stone_in_inventory < 1:
            #     continue
            # if stone_on_tile >= requirements[stone_type]:
            #     continue
            # if stone_on_tile < requirements[stone_type]:
            #     Command.SET.execute(self.client, obj=objects[stone_type])
            stone_in_inventory = getattr(self.inventory.stones, stone_type)
            if stone_in_inventory > 0:
                Command.SET.execute(self.client, obj=objects[stone_type])

    def cheif_call(self):
        if self.fork_latence > 0:
            self.fork_latence -= 1
        if not self.call and self.fork_latence <= 5:
            self.call = True
            call_messsage = self.client.team_name + ":" + "call"
            Command.BROADCAST.execute(self.client, call_messsage, team_name=self.client.team_name )
            return True
        elif self.fork_latence <= 0 and self.entity_count < self.entity_goal:
            Command.FORK.execute(self.client)
            return True
        return False

    def chief_actions(self):
        if not self.child:
            if self.cheif_call():
                return True
            elif self.ready_entity >= self.entity_goal and self.entity_count >= self.entity_goal and self.is_ressources_enough() or self.incantating:
                # print("Ressources are enough in inventory.\n")
                tile = self.__tiles[0]
                requirements = elevation_requirements[str(self.actual_level + 1)]
                self.look_state = State.NOT_UPDATED

                if self.is_players_enough_on_tile(tile, requirements):
                    # print("Players are enough on tile.\n")
                    if self.is_stones_enough_on_tile(tile, requirements):
                        # print("Stones are enough on tile.\n")
                        Command.INCANTATION.execute(self.client)
                    else:
                        self.drop_missing_stones(tile, requirements)
                if self.ready_cooldown < READY_RECURRENCE:
                    self.ready_cooldown += 1
                    Command.LOOK.execute(self.client)
                    Command.INVENTORY.execute(self.client)
                else:
                    incantation_message = self.client.team_name + ":ready=" + str(self.actual_level)
                    Command.BROADCAST.execute(self.client, incantation_message, team_name=self.client.team_name )
                    self.ready_cooldown = 0
                    self.incantating = True
                    self.incantation_mode = True
                return True
        return False

    def explorate(self):
        tile = self.get_best_tile()
        if tile is None:
            rand = random.randint(1, 4)
            if rand == 1:
                self.direction.execute(self.client)
            else:
                Command.FORWARD.execute(self.client)
        else:
            rand = random.randint(1, 5)
            if rand == 1:
                action = random.choice(RANDOM_MOVEMENTS)
                action.execute(self.client)
            else:
                self.directing_to_tile(tile)

    def run(self):
        while (self.client.running == True):
            self.treat_command()

            if len(self.client.queue) >= 1:
                continue
            if (self.look_state == State.NOT_UPDATED):                      # Mettre à jour la vue
                Command.LOOK.execute(self.client)
                self.look_state= State.PENDING
                continue
            if (self.inventory_state == State.NOT_UPDATED or self.movement_count >= MOVEMENT_INVENTORY_UPD):                 # Mettre à jour l'inventaire
                Command.INVENTORY.execute(self.client)
                self.inventory_state = State.PENDING
                continue
            if self.chief_actions():
                continue
            if self.incantation_mode:
                continue

            if (self.inventory_state != State.UPDATED or
                self.look_state != State.UPDATED):
                continue

            if not self.ready and self.inventory.food >= 80:
                if self.child:
                #   print("A child is ready")
                    msg = self.client.team_name + ":food"
                    Command.BROADCAST.execute(self.client, msg)
                else:
                #   print("The leader is ready")
                    self.ready_entity += 1
                self.ready = True

            if self.actual_level == 1 \
            and self.inventory.food >= 18 \
            and self.look_state == State.UPDATED \
            and self.__tiles[0].ressources.stones.linemate >= 1:
                Command.INCANTATION.execute(self.client)
                continue

            self.explorate()


    def go_to_broadcast(self, direction):
        if (direction == 1 or direction == 2 or direction == 8):
            Command.FORWARD.execute(self.client)
        elif (direction == 3):
            Command.LEFT.execute(self.client)
            Command.FORWARD.execute(self.client)
        elif (direction == 7):
            Command.RIGHT.execute(self.client)
            Command.FORWARD.execute(self.client)
        elif (direction == 4 or direction == 5 or direction == 6):
            Command.RIGHT.execute(self.client)
            Command.RIGHT.execute(self.client)
            Command.FORWARD.execute(self.client)
        self.look_state = State.NOT_UPDATED

# ----------------------------- Commands handler ----------------------------- #

    def forward_handle(self, response = "", obj = ""):
        self.look_state = State.NOT_UPDATED
        self.movement_count += 1

    def right_handle(self, response = "", obj = ""):
        self.look_state = State.NOT_UPDATED
        self.movement_count += 1

    def left_handle(self, response = "", obj = ""):
        self.look_state = State.NOT_UPDATED
        self.movement_count += 1

    def look_handle(self, response = "", obj = ""):                     # Exception
        response.strip("[]")
        tiles = response.split(",")
        parsed_tiles = []
        self.__tiles.clear()
        for tile in tiles:
            if tile.strip():
                parsed_tiles.append(tile.strip().split())
            else:
                parsed_tiles.append([])
        for id, tile in enumerate(parsed_tiles):
            self.__tiles.append(Tile(tile, id))
        self.look_state = State.UPDATED
        # # Debug
        # print("Look:")
        # for tile in self.__tiles:
        #     tile.print_all()
        # print("\n")

    def inventory_handle(self, response = "", obj = ""):                # Exception
        response.strip("[]")
        pairs = re.findall(r'(\w+)\s+(\d+)', response)
        parsed = {}
        for k, v in pairs:
            parsed[k] = int(v)
        self.inventory.set_from_dict(parsed)
        self.inventory_state = State.UPDATED
        self.movement_count = 0
        # # Debug
        # self.inventory.print_all()

    def broadcast_handle(self, response = "", obj = ""):
        pass

    def update_shared_inventory(self, text):
        if "picked" in text:
            _, stone = text.split("=", 1)
            stone = stone.strip(" ").strip("'")
            val = getattr(self.shared_inventory, stone)
            setattr(self.shared_inventory, stone, val + 1)
            # # Debug
            # self.shared_inventory.print_all()
            # print("[DEBUG] The stone to add in the shared inventory is: '", stone,"'")
        if "dropped" in text:
            _, stone = text.split("=", 1)
            stone = stone.strip()
            val = getattr(self.shared_inventory, stone)
            setattr(self.shared_inventory, stone, val - 1)
            # # Debug
            # self.shared_inventory.print_all()
            # print("[DEBUG] The stone to add in the shared inventory is: '", stone,"'")

    def chief_exclusive_messages(self, text):
        if not self.child:
            if "here" in text:
                self.entity_count += 1
                # print("Received here, entity_count:", self.entity_count)
                return
            if "food" in text:
                self.ready_entity += 1

    def incantation_messages(self, text, k):
        if "ready" in text and self.child:   # Si quelqu'un donne rdv
            _, level = text.split("=", 1)
            level = level.strip()

            if int(level) != self.actual_level:
                return
            self.incantation_mode = True
            k = int(k)
            if k == 0 and self.look_state == State.UPDATED:                                            # Actuellement déjà sur la case
                tile = self.__tiles[0]
                requirements = elevation_requirements[str(self.actual_level + 1)]
                self.drop_missing_stones(tile, requirements)
            else:                                                   # Pas encore sur la case
                self.go_to_broadcast(k)

    def child_incantation_message(self, text):
        if "incantation" in text:
            _, state = text.split("=", 1)
            state = state.strip()
            if state == "ok":
                self.actual_level += 1

    def message_handle(self, response = "", obj = ""):
        _, rest = response.split(" ", 1)
        k, rest = rest.split(" ", 1)
        # rest = caesar_decrypt(rest, self.client.team_name)
        team, text = rest.split(":", 1)
        team.strip()

        if team != self.client.team_name:
            if not self.child:
                if self.cmd_repeat >= 3:
                    self.cmd_repeat = 0
                    Command.BROADCAST.execute(self.client, text=rest)
                else:
                    self.cmd_repeat += 1
            return

        k = k.strip(",")
        text = text.strip()
        self.update_shared_inventory(text)

        if "call" in text:
            call_response = self.client.team_name + ":" + "here"
            Command.BROADCAST.execute(self.client, call_response, team_name=self.client.team_name)
        self.chief_exclusive_messages(text)
        self.incantation_messages(text, k)
        self.child_incantation_message(text)

    def connect_nbr_handle(self, response = "", obj = ""):              # Exception
        pass

    def fork_handle(self, response = "", obj = ""):
        if response == ACK:
            if not self.child:
                self.entity_count += 1
                # print("Forked, entity_count:", self.entity_count)
                cmd = ["./bin/zappy_ai", "-p", str(self.client.port), "-n", self.client.team_name, "-h", str(self.client.ip), "-child"]
                subprocess.Popen(cmd)

    def eject_handle(self, response = "", obj = ""):                    # ok/ko
        self.look_state = State.NOT_UPDATED

    def dead_handle(self, response = "", obj = ""):                     # Exception
        self.client.running = False

    def take_handle(self, response = "", obj = ""):                     # ok/ko
        self.look_state = State.NOT_UPDATED
        if response == NACK:
            return
        else:
            self.inventory_state = State.NOT_UPDATED
            obj = obj.lower()
            if obj != "food":
                text = self.client.team_name + ":picked=" + obj.lower()
                Command.BROADCAST.execute(self.client, text=text, team_name=self.client.team_name)
                val = getattr(self.shared_inventory, obj)
                setattr(self.shared_inventory, obj, val + 1)

    def set_handle(self, response = "", obj = ""):                      # ok/ko
        self.inventory_state = State.NOT_UPDATED
        if response == NACK:
            return
        else:
            self.look_state = State.NOT_UPDATED
            obj = obj.lower()
            if obj != "food":
                text = self.client.team_name + ":dropped=" + obj.lower()
                Command.BROADCAST.execute(self.client, text=text, team_name=self.client.team_name)
                val = getattr(self.shared_inventory, obj)
                setattr(self.shared_inventory, obj, val - 1)

    def incantation_skip_msg(self, response = "", obj = ""):              # Exception
        pass

    def incantation_handle(self, response = "", obj = ""):
        if response == NACK:
            if self.child:
                pass
            elif not self.child and self.actual_level != 1:
                incantation_failed_msg = self.client.team_name + ":incantation=ko"
                Command.BROADCAST.execute(self.client, incantation_failed_msg, team_name=self.client.team_name )
        if response.startswith("Current level"):
            if not self.child and self.actual_level != 1:
                incantation_succeeded_msg = self.client.team_name + ":incantation=ok"
                Command.BROADCAST.execute(self.client, incantation_succeeded_msg, team_name=self.client.team_name )
                reqs = elevation_requirements[str(self.actual_level)]
                for key, value in reqs.items():
                    if key == "players":
                        continue
                    MAX_STONES[key] -= value
            self.actual_level += 1
        return

# ----------------------------- Setters & Getters ---------------------------- #

    @property
    def inventory(self):
        return self.__inventory
    @inventory.setter
    def inventory(self, value):
        self.__inventory = value

    @property
    def actual_level(self):
        return self.__actual_level
    @actual_level.setter
    def actual_level(self, value):
        self.__actual_level = value

    @property
    def shared_inventory(self):
        return self.__shared_inventory
    @shared_inventory.setter
    def shared_inventory(self, value):
        self.__shared_inventory = value

    @property
    def client(self):
        return self.__client

    @property
    def inventory_state(self):
        return self.__inventory_state
    @inventory_state.setter
    def inventory_state(self, value):
        self.__inventory_state = value


    @property
    def look_state(self):
        return self.__look_state
    @look_state.setter
    def look_state(self, value):
        self.__look_state = value


    @property
    def commands_handle(self):
        return self.__commands_handle

    @property
    def child(self):
        return self.__child;
    @child.setter
    def child(self, value):
        self.__child = value

    @property
    def player_nb(self):
        return self.__player_nb;
    @player_nb.setter
    def player_nb(self, value):
        self.__player_nb = value