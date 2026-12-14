# СПЕЦИФИКАЦИЯ И ТЕХНИЧЕСКАЯ ДОКУМЕНТАЦИЯ ПРОЕКТА
## Курсовой проект: «Сведения об игроках хоккейной команды»

---

## 1. Паспорт проекта и метаданные

| Параметр | Значение |
| :--- | :--- |
| **Учебное заведение** | Белорусский государственный университет информатики и радиоэлектроники (БГУИР) |
| **Факультет / Кафедра** | Факультет компьютерных систем и сетей (ФКСиС), Кафедра ЭВМ / ПОИТ |
| **Дисциплина** | Программирование на языках высокого уровня (ПнаЯВУ / POHLL) |
| **Тема работы** | Программа «Сведения об игроках хоккейной команды» |
| **Студент** | Капшуль Егор Александрович (гр. 550503) |
| **Руководитель / Консультант** | Ковальчук А. М. |
| **Язык разработки** | C++ (стандарт C++17 / C++20) |
| **Срок сдачи / Защита** | Сдача: до 15.12.2026; Защита: 21–28.12.2026 |

---

## 2. Назначение и предметная область

Программа предназначена для автоматизации учета, статистической обработки и управления кадровым составом хоккейной команды. Программа функционирует в автономном режиме, сохраняя и синхронизируя данные в текстовых структурированных файлах без необходимости подключения к СУБД или внешним серверам.

### Почему базовый класс `Player` является абстрактным (виртуальным)?
1. **Концептуальная абстракция предметной области:**
   В реальном хоккее не существует «просто игрока без амплуа». Каждый хоккеист выполняет конкретную игровую функцию: защищает ворота, играет в обороне или атакует. Для абстрактного игрока физически невозможно определить единую формулу рейтинга или единый набор сезонных показателей (у вратаря нет очков и бросков по чужим воротам, а у нападающего нет коэффициента надежности). Наличие хотя бы одной чистой виртуальной функции (`pure virtual function`, синтаксис `= 0`, например `virtual double rating() const = 0;`) делает класс абстрактным и защищает программу от создания бессмысленных объектов-«пустышек» (`Player p;` вызовет ошибку компиляции).
2. **Динамический полиморфизм (Late Binding / V-Table):**
   Контейнер `Team` хранит единый полиморфный массив указателей `Player* players[80]`. Благодаря таблице виртуальных методов (V-Table), вызов `players[i]->rating()` или `players[i]->tableRow()` во время исполнения автоматически диспетчеризуется к реализации конкретного типа (`Goalie`, `LeftDefender`, `CenterForward` и т.д.).
3. **Безопасность управления памятью (Виртуальный деструктор `virtual ~Player()`):**
   При освобождении памяти полиморфного объекта через указатель на базовый класс (`delete players[i];`), если деструктор не виртуальный, вызовется только деструктор `~Player()`. Деструкторы потомков (`~FieldPlayer()`), где освобождается динамический массив сезонов (`delete[] seasons;`), не выполнятся, что приведёт к утечке памяти и неопределённому поведению. Ключевое слово `virtual` у деструктора базового класса гарантирует каскадное освобождение ресурсов снизу вверх.

---

## 3. Архитектура классов (4 уровня наследования)

Классическая хоккейная таксономия декомпозирует состав на 4 логических уровня:

```mermaid
classDiagram
    class Player {
        <<abstract (Level 1)>>
        +int number
        +string surname, name
        +Date birthDate
        +Position position
        +int height, weight
        +Hand hand
        +Status status
        +bool active
        +Date contractEnd
        +int games, penaltyMinutes, seasonsCount
        +clone()* Player*
        +rating()* double
        +seasonRating(n)* double
        +setField(field, value) void
        +age() int
        +daysToContractEnd() int
    }

    class Goalie {
        <<concrete (Level 2)>>
        +int minutes, shots, goalsAgainst, shutouts
        +GoalieSeason* seasons
        +gaa() double
        +savePercent() double
        +rating() double (SV% - GAA*5)
        +clone() Player*
    }

    class FieldPlayer {
        <<abstract (Level 2)>>
        +int goals, assists
        +SkaterSeason* seasons
        +int seasonsCapacity
        +points() int
        +pointsPerGame() double
        +addSeason(season) void
    }

    class Defender {
        <<abstract (Level 3)>>
        +int plusMinus
        +int blockedShots
        +rating() double (PPG + plusMinus/50)
    }

    class Forward {
        <<abstract (Level 3)>>
        +int shotsOnGoal
        +int gameWinningGoals
        +rating() double (PPG)
    }

    class LeftDefender {
        <<concrete (Level 4)>>
        +clone() Player*
    }

    class RightDefender {
        <<concrete (Level 4)>>
        +clone() Player*
    }

    class CenterForward {
        <<concrete (Level 4)>>
        +int faceoffsWon, faceoffsTotal
        +faceoffWinPercent() double
        +rating() double (PPG + FO%*0.2)
        +clone() Player*
    }

    class LeftForward {
        <<concrete (Level 4)>>
        +clone() Player*
    }

    class RightForward {
        <<concrete (Level 4)>>
        +clone() Player*
    }

    Player <|-- Goalie
    Player <|-- FieldPlayer
    FieldPlayer <|-- Defender
    FieldPlayer <|-- Forward
    Defender <|-- LeftDefender
    Defender <|-- RightDefender
    Forward <|-- CenterForward
    Forward <|-- LeftForward
    Forward <|-- RightForward
```

### Назначение уровней:
- **Уровень 1 (`Player`)**: Общий абстрактный базовый класс. Инкапсулирует биометрические параметры, контрактные данные, статус, номер, игровые итоги и фабричные методы.
- **Уровень 2 (`Goalie` и `FieldPlayer`)**:
  - `Goalie` — конкретный класс вратаря, хранит специфические параметры голкипера (минуты, броски, пропущенные шайбы, сухие матчи).
  - `FieldPlayer` — абстрактный класс полевых игроков. Инкапсулирует динамический массив структур `SkaterSeason* seasons` с геометрическим расширением, голы, передачи, очки и очки за игру ($PPG$).
- **Уровень 3 (`Defender` и `Forward`)**:
  - `Defender` — абстрактный класс защитников. Добавляет показатель полезности $+/-$ и заблокированные броски. Рейтинг защитника учитывает надёжность игры в обороне.
  - `Forward` — абстрактный класс нападающих. Инкапсулирует броски в створ и победные шайбы ($GWG$).
- **Уровень 4 (Конкретные амплуа)**:
  - `LeftDefender`, `RightDefender` — позиционные защитники левого и правого флангов.
  - `CenterForward` — центральный нападающий. Обладает ключевой характеристикой центров: статистика и процент выигранных вбрасываний (`faceoffWinPercent()`), влияющий на его рейтинг.
  - `LeftForward`, `RightForward` — левый и правый крайние нападающие (wingers).

---

## 4. Каталог файлов входных данных и отчетов

### 4.1. Входные файлы (База данных)
Все текстовые таблицы выровнены по столбцам, колонки разделяются $\ge 2$ пробелами:
* [players.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players.txt) — общий состав команды (20 игроков), сгруппированный по 6 амплуа с комментариями `# <Амплуа>`.
* [players_goalies.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_goalies.txt) — отдельный входной файл вратарей (3 игрока).
* [players_left_defenders.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_left_defenders.txt) — отдельный входной файл левых защитников (3 игрока).
* [players_right_defenders.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_right_defenders.txt) — отдельный входной файл правых защитников (3 игрока).
* [players_center_forwards.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_center_forwards.txt) — отдельный входной файл центральных нападающих (3 игрока).
* [players_left_forwards.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_left_forwards.txt) — отдельный входной файл левых нападающих (4 игрока).
* [players_right_forwards.txt](file:///home/mephedrone/study/pnajavoo/coursouch/players_right_forwards.txt) — отдельный входной файл правых нападающих (4 игрока).
* [seasons.txt](file:///home/mephedrone/study/pnajavoo/coursouch/seasons.txt) — сезоны 2023–2025 гг., структурированные по амплуа игроков.

### 4.2. Выходные файлы отчетов
* [team_report.txt](file:///home/mephedrone/study/pnajavoo/coursouch/team_report.txt) — полный протокол состава команды с указанием конкретных амплуа каждого игрока.
* [search_result.txt](file:///home/mephedrone/study/pnajavoo/coursouch/search_result.txt) — результаты выборки по условиям с новыми амплуа.
* [sorted_result.txt](file:///home/mephedrone/study/pnajavoo/coursouch/sorted_result.txt) — результаты сортировки по очкам.
* [expiring_contracts.txt](file:///home/mephedrone/study/pnajavoo/coursouch/expiring_contracts.txt) — выборка игроков с истекающими контрактами ($\le 200$ дней).
* [dinamika_Orlov_17.txt](file:///home/mephedrone/study/pnajavoo/coursouch/dinamika_Orlov_17.txt) — динамика рейтинга левого нападающего.
* [dinamika_Volkov_9.txt](file:///home/mephedrone/study/pnajavoo/coursouch/dinamika_Volkov_9.txt) — динамика рейтинга центрального нападающего.
* [dinamika_Smirnov_30.txt](file:///home/mephedrone/study/pnajavoo/coursouch/dinamika_Smirnov_30.txt) — динамика рейтинга вратаря.
