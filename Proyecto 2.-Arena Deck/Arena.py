from __future__ import annotations

from collections import deque
from dataclasses import dataclass
import random
from typing import Callable, List, Optional, Tuple


RARITY_ORDER = {
    "Común": 1,
    "Poco Común": 2,
    "Rara": 3,
    "Épica": 4,
    "Legendaria": 5,
}


@dataclass(frozen=True)
class Card:
    card_id: int
    name: str
    cost: int
    card_type: str  # "Ataque", "Defensa", "Curación"
    power: int
    rarity: str


BASE_CATALOG: List[Card] = [
    Card(101, "Golpe Rápido", 1, "Ataque", 3, "Común"),
    Card(102, "Escudo de Madera", 1, "Defensa", 4, "Común"),
    Card(103, "Poción Menor", 1, "Curación", 3, "Común"),
    Card(104, "Daga Sombría", 2, "Ataque", 5, "Común"),
    Card(105, "Muralla de Hierro", 2, "Defensa", 6, "Común"),
    Card(106, "Vendaje Táctico", 2, "Curación", 5, "Común"),
    Card(107, "Flecha Ígnea", 3, "Ataque", 7, "Poco Común"),
    Card(108, "Barrera Rúnica", 3, "Defensa", 8, "Poco Común"),
    Card(109, "Elixir Vital", 3, "Curación", 7, "Poco Común"),
    Card(110, "Espada Solar", 4, "Ataque", 9, "Poco Común"),
    Card(111, "Bastión de Acero", 4, "Defensa", 10, "Poco Común"),
    Card(112, "Lanza Eléctrica", 4, "Ataque", 10, "Rara"),
    Card(113, "Bendición Ancestral", 4, "Curación", 9, "Rara"),
    Card(114, "Martillo Sísmico", 5, "Ataque", 12, "Rara"),
    Card(115, "Égida Titánica", 5, "Defensa", 13, "Rara"),
    Card(116, "Tormenta Arcana", 6, "Ataque", 15, "Épica"),
    Card(117, "Renacer Fénix", 6, "Curación", 14, "Épica"),
    Card(118, "Santuario Blindado", 6, "Defensa", 16, "Épica"),
    Card(119, "Meteoro Carmesí", 7, "Ataque", 18, "Legendaria"),
    Card(120, "Juicio del Dragón", 8, "Ataque", 22, "Legendaria"),
]


# ==============================================================================
# 1. ALGORITMOS PROPIOS DE ORDENAMIENTO (SIN FUNCIONES NATIVAS)
# ==============================================================================

def merge_sort(items: List[Card], key_fn: Callable[[Card], object]) -> List[Card]:
    """MergeSort O(n log n) para el catálogo maestro."""
    if len(items) <= 1:
        return list(items)

    mid = len(items) // 2
    left = merge_sort(items[:mid], key_fn)
    right = merge_sort(items[mid:], key_fn)
    return _merge(left, right, key_fn)


def _merge(left: List[Card], right: List[Card], key_fn: Callable[[Card], object]) -> List[Card]:
    merged: List[Card] = []
    i = 0
    j = 0

    while i < len(left) and j < len(right):
        if key_fn(left[i]) <= key_fn(right[j]):
            merged.append(left[i])
            i += 1
        else:
            merged.append(right[j])
            j += 1

    while i < len(left):
        merged.append(left[i])
        i += 1

    while j < len(right):
        merged.append(right[j])
        j += 1

    return merged


def insertion_sort(items: List[Card], key_fn: Callable[[Card], object], descending: bool = False) -> Tuple[List[Card], int]:
    """InsertionSort O(n^2) in-place (sobre copia) para ordenar la mano en vivo."""
    arr = list(items)
    comparisons = 0

    for i in range(1, len(arr)):
        current = arr[i]
        current_key = key_fn(current)
        j = i - 1

        while j >= 0:
            comparisons += 1
            j_key = key_fn(arr[j])
            should_shift = (j_key < current_key) if descending else (j_key > current_key)
            if not should_shift:
                break
            arr[j + 1] = arr[j]
            j -= 1

        arr[j + 1] = current

    return arr, comparisons


# ==============================================================================
# 2. BÚSQUEDA BINARIA PROPIA CON CONTEO DE COMPARACIONES
# ==============================================================================

def binary_search_by_id(sorted_catalog: List[Card], target_id: int) -> Tuple[Optional[Card], int]:
    """Búsqueda binaria sobre catálogo ordenado por card_id."""
    low = 0
    high = len(sorted_catalog) - 1
    comparisons = 0

    while low <= high:
        mid = (low + high) // 2
        mid_card = sorted_catalog[mid]

        comparisons += 1
        if mid_card.card_id == target_id:
            return mid_card, comparisons

        comparisons += 1
        if mid_card.card_id < target_id:
            low = mid + 1
        else:
            high = mid - 1

    return None, comparisons


def _normalize_name(name: str) -> str:
    replacements = {
        "á": "a", "é": "e", "í": "i", "ó": "o", "ú": "u",
        "Á": "a", "É": "e", "Í": "i", "Ó": "o", "Ú": "u",
    }
    cleaned = "".join(replacements.get(ch, ch) for ch in name).strip().lower()
    return cleaned


def binary_search_by_name(sorted_catalog: List[Card], target_name: str) -> Tuple[Optional[Card], int]:
    """Búsqueda binaria sobre catálogo ordenado por nombre normalizado."""
    target = _normalize_name(target_name)
    low = 0
    high = len(sorted_catalog) - 1
    comparisons = 0

    while low <= high:
        mid = (low + high) // 2
        mid_card = sorted_catalog[mid]
        mid_name = _normalize_name(mid_card.name)

        comparisons += 1
        if mid_name == target:
            return mid_card, comparisons

        comparisons += 1
        if mid_name < target:
            low = mid + 1
        else:
            high = mid - 1

    return None, comparisons


# ==============================================================================
# 3. ESTRUCTURAS DE MAZO Y ESTADO DEL JUGADOR
# ==============================================================================

class DeckPile:
    """Maneja robo (Cola FIFO), descarte (Pila LIFO) y reciclaje automático."""

    def __init__(self, initial_cards: List[Card]) -> None:
        cards_copy = list(initial_cards)
        random.shuffle(cards_copy)
        self.draw_queue: deque[Card] = deque(cards_copy)
        self.discard_pile: List[Card] = []

    def total_cards(self, hand: List[Card]) -> int:
        return len(self.draw_queue) + len(self.discard_pile) + len(hand)

    def recycle_if_needed(self) -> bool:
        if not self.draw_queue and self.discard_pile:
            recycled = list(self.discard_pile)
            self.discard_pile.clear()
            random.shuffle(recycled)
            self.draw_queue.extend(recycled)
            return True
        return False

    def draw(self, count: int, hand: List[Card], max_hand: int = 7) -> Tuple[int, bool]:
        drawn = 0
        recycled_any = False

        for _ in range(count):
            if len(hand) >= max_hand:
                break
            if not self.draw_queue:
                if self.recycle_if_needed():
                    recycled_any = True
                else:
                    break
            card = self.draw_queue.popleft()
            hand.append(card)
            drawn += 1

        return drawn, recycled_any

    def discard(self, card: Card) -> None:
        self.discard_pile.append(card)

    def add_to_discard(self, card: Card) -> None:
        self.discard_pile.append(card)


class Player:
    def __init__(self, name: str, deck_cards: List[Card], max_hp: int = 30, gold: int = 10) -> None:
        self.name = name
        self.max_hp = max_hp
        self.hp = max_hp
        self.shield = 0
        self.mana = 0
        self.max_mana = 0
        self.gold = gold
        self.deck = DeckPile(deck_cards)
        self.hand: List[Card] = []

    def start_turn(self, turn_number: int) -> bool:
        self.shield = 0
        self.max_mana = min(10, turn_number)
        self.mana = self.max_mana
        _, recycled = self.deck.draw(5, self.hand)
        return recycled

    def end_turn_discard_hand(self) -> None:
        while self.hand:
            self.deck.discard(self.hand.pop())

    def take_damage(self, amount: int) -> int:
        absorbed = min(self.shield, amount)
        self.shield -= absorbed
        remaining = amount - absorbed
        self.hp = max(0, self.hp - remaining)
        return remaining


# ==============================================================================
# 4. MOTOR DE JUEGO, TIENDA Y CATÁLOGO
# ==============================================================================

def build_starter_deck(catalog: List[Card]) -> List[Card]:
    by_id = {c.card_id: c for c in catalog}
    starter_ids = [
        101, 101, 102, 102, 103, 104,
        105, 106, 107, 108, 109, 112,
    ]
    return [by_id[cid] for cid in starter_ids]


def card_price(card: Card) -> int:
    rarity_prices = {
        "Común": 4,
        "Poco Común": 7,
        "Rara": 10,
        "Épica": 14,
        "Legendaria": 19,
    }
    return rarity_prices.get(card.rarity, 6)


def format_card(card: Card) -> str:
    return (
        f"[{card.card_id}] {card.name:<20} | Costo: {card.cost} | "
        f"{card.card_type:<8} {card.power:>2} | {card.rarity}"
    )


def play_card(caster: Player, target: Player, index: int) -> Tuple[bool, str]:
    if index < 0 or index >= len(caster.hand):
        return False, "Índice de carta inválido."

    card = caster.hand[index]
    if caster.mana < card.cost:
        return False, f"Maná insuficiente (tienes {caster.mana}, cuesta {card.cost})."

    caster.mana -= card.cost
    caster.hand.pop(index)
    caster.deck.discard(card)

    if card.card_type == "Ataque":
        hp_lost = target.take_damage(card.power)
        msg = f"{caster.name} jugó {card.name}: infligió {card.power} de daño ({hp_lost} directo a HP)."
    elif card.card_type == "Defensa":
        caster.shield += card.power
        msg = f"{caster.name} jugó {card.name}: ganó +{card.power} de Escudo."
    elif card.card_type == "Curación":
        before = caster.hp
        caster.hp = min(caster.max_hp, caster.hp + card.power)
        healed = caster.hp - before
        msg = f"{caster.name} jugó {card.name}: curó +{healed} HP."
    else:
        msg = f"{caster.name} jugó {card.name}."

    return True, msg


def print_status(player: Player, bot: Player, turn: int) -> None:
    print("\n" + "=" * 72)
    print(f"TURNO {turn} | {player.name}: {player.hp}/{player.max_hp} HP, Escudo {player.shield}, Maná {player.mana}/{player.max_mana}, Oro {player.gold}")
    print(f"         | {bot.name}: {bot.hp}/{bot.max_hp} HP, Escudo {bot.shield}, Maná {bot.mana}/{bot.max_mana}")
    print(f"Mazo robo: {len(player.deck.draw_queue)} | Descarte: {len(player.deck.discard_pile)} | Total mazo: {player.deck.total_cards(player.hand)}")
    print("-" * 72)
    print("TU MANO:")
    if not player.hand:
        print("  (Vacía)")
    for i, card in enumerate(player.hand, start=1):
        print(f"  {i}. {format_card(card)}")
    print("=" * 72)


def open_catalog_and_shop(player: Player, master_catalog: List[Card]) -> None:
    catalog_by_id = merge_sort(master_catalog, lambda c: c.card_id)
    catalog_by_name = merge_sort(master_catalog, lambda c: _normalize_name(c.name))
    current_view = list(catalog_by_id)

    while True:
        print("\n--- TIENDA / CATÁLOGO (MergeSort + Búsqueda Binaria) ---")
        print(f"Tu Oro: {player.gold}")
        for c in current_view:
            print(f"  {format_card(c)} | Precio: {card_price(c)} oro")

        print("\nOpciones:")
        print("  [1] Ordenar catálogo por ID (MergeSort)")
        print("  [2] Ordenar catálogo por Costo (MergeSort)")
        print("  [3] Ordenar catálogo por Nombre (MergeSort)")
        print("  [4] Ordenar catálogo por Rareza (MergeSort)")
        print("  [5] Buscar carta por ID (Búsqueda Binaria)")
        print("  [6] Buscar carta por Nombre (Búsqueda Binaria)")
        print("  [7] Comprar carta por ID (se añade a tu pila de descarte)")
        print("  [0] Volver al combate")

        choice = input("Elige una opción: ").strip()

        if choice == "1":
            current_view = merge_sort(master_catalog, lambda c: c.card_id)
        elif choice == "2":
            current_view = merge_sort(master_catalog, lambda c: (c.cost, c.card_id))
        elif choice == "3":
            current_view = merge_sort(master_catalog, lambda c: _normalize_name(c.name))
        elif choice == "4":
            current_view = merge_sort(master_catalog, lambda c: (RARITY_ORDER.get(c.rarity, 0), c.card_id))
        elif choice == "5":
            raw_id = input("ID a buscar (101-120): ").strip()
            if raw_id.isdigit():
                found, comps = binary_search_by_id(catalog_by_id, int(raw_id))
                print(f"Comparaciones realizadas: {comps}")
                print("Resultado:", format_card(found) if found else "No encontrada.")
            else:
                print("ID inválido.")
        elif choice == "6":
            name = input("Nombre a buscar: ").strip()
            found, comps = binary_search_by_name(catalog_by_name, name)
            print(f"Comparaciones realizadas: {comps}")
            print("Resultado:", format_card(found) if found else "No encontrada.")
        elif choice == "7":
            raw_id = input("ID de la carta a comprar: ").strip()
            if not raw_id.isdigit():
                print("ID inválido.")
                continue
            found, comps = binary_search_by_id(catalog_by_id, int(raw_id))
            print(f"Búsqueda binaria ({comps} comparaciones).")
            if not found:
                print("Carta no existe en el catálogo.")
                continue
            price = card_price(found)
            if player.gold < price:
                print(f"Oro insuficiente (necesitas {price}, tienes {player.gold}).")
                continue
            player.gold -= price
            player.deck.add_to_discard(found)
            print(f"Compraste {found.name} por {price} oro. Se agregó a tu pila de descarte.")
        elif choice == "0":
            break
        else:
            print("Opción no válida.")


def bot_turn(bot: Player, player: Player) -> None:
    print(f"\n--- Turno de {bot.name} ---")
    while True:
        affordable = [i for i, c in enumerate(bot.hand) if c.cost <= bot.mana]
        if not affordable:
            break

        # Prioridad simple: curar si HP <= 12, defender si escudo == 0 y hay defensa, si no atacar
        chosen_idx = affordable[0]
        if bot.hp <= 12:
            heals = [i for i in affordable if bot.hand[i].card_type == "Curación"]
            if heals:
                chosen_idx = max(heals, key=lambda i: bot.hand[i].power)
        if chosen_idx == affordable[0] and bot.shield == 0:
            defs = [i for i in affordable if bot.hand[i].card_type == "Defensa"]
            if defs:
                chosen_idx = max(defs, key=lambda i: bot.hand[i].power)
        attacks = [i for i in affordable if bot.hand[i].card_type == "Ataque"]
        if attacks and (bot.hp > 12 or bot.shield > 0):
            chosen_idx = max(attacks, key=lambda i: bot.hand[i].power)

        ok, msg = play_card(bot, player, chosen_idx)
        if ok:
            print(" ", msg)
        else:
            break

        if player.hp <= 0:
            break


def main() -> None:
    master_catalog = list(BASE_CATALOG)
    player = Player("Jugador", build_starter_deck(master_catalog), max_hp=30, gold=10)
    bot = Player("Bot Táctico", build_starter_deck(master_catalog), max_hp=30, gold=10)

    turn = 1
    print("¡Bienvenido a ARENA DECK!")

    while player.hp > 0 and bot.hp > 0:
        recycled_p = player.start_turn(turn)
        if recycled_p:
            print("Tu pila de descarte fue reciclada y mezclada en tu mazo de robo.")

        while player.hp > 0 and bot.hp > 0:
            print_status(player, bot, turn)
            print("Acciones: [1-N] Jugar carta | [o1] Ordenar mano por Costo (InsertionSort) | [o2] Por Poder | [t] Tienda/Catálogo | [e] Terminar turno")
            action = input("> ").strip().lower()

            if action == "e":
                break
            if action == "t":
                open_catalog_and_shop(player, master_catalog)
                continue
            if action == "o1":
                player.hand, comps = insertion_sort(player.hand, lambda c: (c.cost, c.card_id))
                print(f"Mano ordenada por Costo con InsertionSort ({comps} comparaciones).")
                continue
            if action == "o2":
                player.hand, comps = insertion_sort(player.hand, lambda c: c.power, descending=True)
                print(f"Mano ordenada por Poder con InsertionSort ({comps} comparaciones).")
                continue
            if action.isdigit():
                idx = int(action) - 1
                ok, msg = play_card(player, bot, idx)
                print(msg)
                continue
            print("Comando no reconocido.")

        if bot.hp <= 0:
            break

        # Recompensa leve de oro por turno para poder comprar cartas en la tienda
        player.gold += 3

        recycled_b = bot.start_turn(turn)
        if recycled_b:
            print("El Bot recicló su pila de descarte.")
        bot_turn(bot, player)
        bot.end_turn_discard_hand()

        turn += 1

    print("\n" + "=" * 72)
    if player.hp > 0 and bot.hp <= 0:
        print("¡VICTORIA! Redujiste a 0 HP al Bot.")
    elif bot.hp > 0 and player.hp <= 0:
        print("DERROTA. El Bot redujo tu HP a 0.")
    else:
        print("EMPATE.")
    print("=" * 72)


if __name__ == "__main__":
    main()