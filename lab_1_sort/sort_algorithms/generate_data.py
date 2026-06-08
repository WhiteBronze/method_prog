"""
generate_data.py
Генерация CSV-файлов данными для задания.
Кодировка подходит для Excel.
"""

import csv
import os
import random


MALE_NAMES = [
    "Александр", "Сергей", "Владимир", "Андрей", "Алексей",
    "Дмитрий", "Максим", "Евгений", "Иван", "Николай",
    "Михаил", "Фёдор", "Пётр", "Василий", "Константин"
]

MALE_PATRONYMICS = [
    "Александрович", "Сергеевич", "Владимирович",
    "Андреевич", "Алексеевич", "Дмитриевич",
    "Михайлович", "Фёдорович", "Петрович", "Васильевич"
]

MALE_SURNAMES = [
    "Иванов", "Петров", "Сидоров", "Козлов", "Новиков",
    "Морозов", "Попов", "Волков", "Соколов", "Лебедев",
    "Зайцев", "Павлов", "Семёнов", "Голубев", "Виноградов",
    "Богданов", "Воробьёв", "Фёдоров", "Михайлов",
    "Беляев", "Тарасов", "Белов", "Комаров",
    "Орлов", "Киселёв", "Макаров", "Андреев"
]

FEMALE_NAMES = [
    "Анастасия", "Елена", "Ольга", "Наталья", "Татьяна",
    "Ирина", "Мария", "Юлия", "Екатерина", "Анна",
    "Людмила", "Светлана", "Надежда", "Галина", "Тамара"
]

FEMALE_PATRONYMICS = [
    "Александровна", "Сергеевна", "Владимировна",
    "Андреевна", "Алексеевна", "Дмитриевна",
    "Михайловна", "Фёдоровна", "Петровна", "Васильевна"
]

FEMALE_SURNAMES = [
    "Иванова", "Петрова", "Сидорова", "Козлова", "Новикова",
    "Морозова", "Попова", "Волкова", "Соколова", "Лебедева",
    "Зайцева", "Павлова", "Семёнова", "Голубева", "Виноградова",
    "Богданова", "Воробьёва", "Фёдорова", "Михайлова",
    "Беляева", "Тарасова", "Белова", "Комарова",
    "Орлова", "Киселёва", "Макарова", "Андреева"
]

SIZES = [100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 75000, 100000]


def random_person():
    gender = random.choice(["male", "female"])

    if gender == "male":
        surname = random.choice(MALE_SURNAMES)
        name = random.choice(MALE_NAMES)
        patronymic = random.choice(MALE_PATRONYMICS)
    else:
        surname = random.choice(FEMALE_SURNAMES)
        name = random.choice(FEMALE_NAMES)
        patronymic = random.choice(FEMALE_PATRONYMICS)

    full_name = f"{surname} {name} {patronymic}"

    birth = random.randint(1700, 2000)

    current_year = 2025
    current_age = current_year - birth

    can_be_alive = current_age <= 110

    is_alive = can_be_alive and random.random() < 0.2

    if is_alive:
        death = 0
    else:
        age = random.randint(18, 100)
        death = birth + age

        if death > current_year:
            death = current_year

    children = random.randint(0, 7)

    return [full_name, birth, death, children]


def generate_file(filename, count):
    with open(filename, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)

        writer.writerow([
            "full_name",
            "birth_year",
            "death_year",
            "children"
        ])

        for _ in range(count):
            writer.writerow(random_person())


os.makedirs("data", exist_ok=True)

for size in SIZES:
    filename = f"data/genealogy_{size}.csv"
    generate_file(filename, size)

print("\Генерация выполнена успешно.")