// hockey.h
// Программа «Сведения об игроках хоккейной команды».
// Только объявления: реализация методов будет в отдельном файле.
//
// Иерархия:  Player (абстрактный)  ->  Skater (полевой игрок)
//                                  ->  Goalie (вратарь)
// Команда (Team) хранит указатели на Player, поэтому в одном массиве
// лежат объекты обоих типов и вызываются их собственные методы.
//
// Ошибки сообщаются стандартными исключениями:
//   std::runtime_error     - файл не открылся
//   std::invalid_argument  - неверная строка файла, неверный ввод, дубль номера
//   std::out_of_range      - выход за границы массива или переполнение команды

#ifndef HOCKEY_H
#define HOCKEY_H

#include <iostream>
#include <string>

// ============================================================================
// Константы
// ============================================================================

constexpr int MAX_PLAYERS = 80;   // максимум игроков в команде
constexpr int FIELD_COUNT = 22;   // количество значений в перечислении Field

constexpr const char* DEFAULT_SEARCH_FILE = "search_result.txt";  // файл результата поиска по умолчанию
constexpr const char* DEFAULT_SORT_FILE   = "sorted_result.txt";  // файл результата сортировки по умолчанию

// ============================================================================
// Перечисления
// ============================================================================

// Амплуа. От него зависит класс объекта: вратарь -> Goalie, полевой -> Skater.
enum class Position { Goalie, Skater };

// Хват клюшки.
enum class Hand { Left, Right };

// Состояние игрока: в строю, травма, дисквалификация.
enum class Status { Ready, Injured, Suspended };

// Операции сравнения в поиске. Значения совпадают с номерами пунктов меню.
enum class Op { Equal = 1, NotEqual, Less, LessOrEqual, Greater, GreaterOrEqual, Contains };

// Поля игрока для поиска, сортировки и редактирования.
// Значения совпадают с номерами пунктов меню (1..FIELD_COUNT).
enum class Field {
    Number = 1,     //  1 Номер
    Surname,        //  2 Фамилия
    Name,           //  3 Имя
    BirthDate,      //  4 Дата рождения
    Age,            //  5 Возраст (вычисляется)
    Position,       //  6 Амплуа
    Height,         //  7 Рост
    Weight,         //  8 Вес
    Hand,           //  9 Хват
    Status,         // 10 Статус
    Active,         // 11 Активен (в активном составе)
    ContractEnd,    // 12 Контракт до
    ContractDays,   // 13 Дней до конца контракта (вычисляется)
    Games,          // 14 Игры (итог по сезонам)
    PenaltyMinutes, // 15 Штрафные минуты (итог по сезонам)
    Goals,          // 16 Голы (только полевые)
    Assists,        // 17 Передачи (только полевые)
    Points,         // 18 Очки (только полевые)
    Rating,         // 19 Рейтинг (формула зависит от типа игрока)
    Gaa,            // 20 Коэффициент надёжности (только вратари)
    SavePercent,    // 21 Процент отражённых бросков (только вратари)
    Shutouts        // 22 «Сухие» матчи (только вратари)
};

// ============================================================================
// Вспомогательные функции
// ============================================================================

// Преобразование перечислений в русский текст файлов и обратно.
// fromString бросает std::invalid_argument при неизвестном значении.
std::string positionToString(Position position);   // "вратарь" / "полевой"
std::string handToString(Hand hand);               // "левый" / "правый"
std::string statusToString(Status status);         // "в строю" / "травма" / "дисквалификация"
Position positionFromString(const std::string& text);
Hand     handFromString(const std::string& text);
Status   statusFromString(const std::string& text);

std::string fieldName(Field field);        // название поля для меню, например "Дней до контракта"
std::string opName(Op op);                 // "=", "!=", "<", "<=", ">", ">=", "содержит"

bool isNumericField(Field field);          // поле сравнивается как число (даты - через toDays())
bool isDateField(Field field);             // BirthDate или ContractEnd
bool isEditableField(Field field);         // поле можно менять через Player::setField

std::string seasonLabel(int year);         // 2024 -> "2024/25"
std::string translit(const std::string& text);  // кириллица (UTF-8) -> латиница; не буквы -> '_'

// ============================================================================
// Date - дата
// ============================================================================

struct Date {
    int day;
    int month;
    int year;

    Date();                                  // 01.01.2000
    Date(int day, int month, int year);

    bool isValid() const;                    // существует ли такая дата в календаре
    std::string toString() const;            // "дд.мм.гггг"
    static Date fromString(const std::string& text);  // разбор "дд.мм.гггг"; invalid_argument при ошибке
    static Date today();                     // текущая системная дата
    int toDays() const;                      // число дней от фиксированной даты отсчёта (для сравнения и разности)
};

// ============================================================================
// Статистика одного сезона
// В файлах данных колонки разделены двумя и более пробелами (внутри поля возможен
// одиночный пробел, например «в строю»). Строка сезона в seasons.txt: "номер  <поля сезона>".
// Методы ниже работают с частью строки после номера игрока.
// ============================================================================

// Сезон полевого игрока.
struct SkaterSeason {
    int year;             // год начала сезона (2024 -> 2024/25)
    int games;
    int goals;
    int assists;
    int penaltyMinutes;

    SkaterSeason();
    SkaterSeason(int year, int games, int goals, int assists, int penaltyMinutes);

    int points() const;                      // голы + передачи
    std::string toString() const;            // "год  игры  голы  передачи  штраф"
    static SkaterSeason fromString(const std::string& text);  // invalid_argument при ошибке
};

// Сезон вратаря. Хранятся исходные счётчики, показатели вычисляются.
struct GoalieSeason {
    int year;
    int games;
    int minutes;          // минуты на льду
    int shots;            // броски по воротам
    int goalsAgainst;     // пропущенные шайбы
    int shutouts;         // «сухие» матчи

    GoalieSeason();
    GoalieSeason(int year, int games, int minutes, int shots, int goalsAgainst, int shutouts);

    double gaa() const;                      // пропущенные * 60 / минуты (0, если минут нет)
    double savePercent() const;              // (броски - пропущенные) / броски * 100 (0, если бросков нет)
    std::string toString() const;            // "год  игры  минуты  броски  пропущено  сухие"
    static GoalieSeason fromString(const std::string& text);  // invalid_argument при ошибке
};

// ============================================================================
// Player - абстрактный игрок
// ============================================================================

class Player {
public:
    // Поля открыты для чтения. Менять их безопасно через setField (с проверкой значений).
    int number;                // игровой номер (1..99), уникален в команде
    std::string surname;
    std::string name;
    Date birthDate;
    Position position;         // задаётся при создании, определяет тип объекта
    int height;                // рост, см
    int weight;                // вес, кг
    Hand hand;
    Status status;
    bool active;               // true - в активном составе, false - контракт есть, но в заявку не входит
    Date contractEnd;          // дата окончания контракта
    int games;                 // итог по сезонам
    int penaltyMinutes;        // итог по сезонам
    int seasonsCount;          // сколько сезонов у игрока (увеличивается в addSeason() потомков)

protected:
    // Прибавляет данные сезона к общим итогам. Вызывается из addSeason() потомков.
    void addToTotals(int seasonGames, int seasonPenaltyMinutes);

private:
    // Спрашивает номер сезона; пустой ввод даёт defaultValue.
    // Повторяет вопрос, пока ввод не станет числом 1..seasonsCount.
    int askSeasonNumber(const std::string& prompt, int defaultValue) const;

    // Дописывает dynamicsText(first, second) в файл dinamika_<translit(фамилия)>_<номер>.txt
    // (файл создаётся, если его нет).
    void saveDynamics(int first, int second) const;

public:
    Player();
    Player(int number, const std::string& surname, const std::string& name,
           const Date& birthDate, Position position, int height, int weight,
           Hand hand, Status status, bool active, const Date& contractEnd);
    virtual ~Player();

    // Единственная точка изменения полей с проверкой значения (используется в Team::edit и при чтении файла).
    // Значение передаётся текстом: даты - "дд.мм.гггг", Active - "да"/"нет", Hand и Status - русские названия.
    // Допустимые значения: номер 1..99, фамилия и имя не пустые, дата рождения не в будущем,
    // рост 100..250, вес 40..200, дата окончания контракта корректная.
    // Не редактируются: амплуа (определяет тип объекта), статистика (копится из сезонов через
    // addSeason()) и вычисляемые поля.
    // invalid_argument, если поле нередактируемое или значение неверно.
    void setField(Field field, const std::string& value);

    // ---- Вычисляемые значения ----
    int age() const;                    // полных лет на текущую системную дату
    int daysToContractEnd() const;      // дней до конца контракта; отрицательное, если контракт истёк

    // ---- Виртуальный интерфейс (разный у Skater и Goalie) ----

    // Рейтинг за всю карьеру.
    virtual double rating() const = 0;
    // Рейтинг за сезон с порядковым номером n (1 - самый ранний). out_of_range, если n неверен.
    virtual double seasonRating(int n) const = 0;
    // Год начала сезона с порядковым номером n.
    virtual int seasonYear(int n) const = 0;

    // Строка сезона номер i для seasons.txt, без номера игрока (номер добавляет appendToFile).
    virtual std::string seasonToString(int i) const = 0;
    // Разбирает строку сезона (без номера игрока) и вызывает addSeason(). invalid_argument при ошибке.
    virtual void addSeasonFromString(const std::string& text) = 0;

    // Блок для файла динамики: заголовок, два сезона, изменение рейтинга и формула рейтинга.
    virtual std::string dynamicsText(int first, int second) const = 0;

    // Есть ли у этого типа игрока поле (голы у вратаря, GAA у полевого - нет).
    // Базовая версия отвечает за общие поля, потомки добавляют свои.
    virtual bool hasField(Field field) const;
    // Значение поля как число (даты - toDays()). Только для числовых полей и если hasField().
    virtual double fieldNumber(Field field) const;
    // Значение поля как текст (для текстовых полей и вывода).
    virtual std::string fieldText(Field field) const;

    // ---- Общие методы ----

    // Сравнение рейтинга двух сезонов (интерактивно):
    // показывает сезоны игрока с номерами, спрашивает первый и второй (Enter - два последних),
    // проверяет ввод, выводит блок динамики и разницу рейтингов,
    // спрашивает «Сохранить в файл? (д/н)» и при «да» дописывает блок в файл динамики игрока.
    // Возвращает разницу seasonRating(second) - seasonRating(first).
    // Если сезонов меньше двух - сообщает об этом и возвращает 0.
    double ratingChange();

    // Строка игрока для players.txt (одинакова для обоих типов, статистики в ней нет):
    // "номер  фамилия  имя  дата рождения  амплуа  рост  вес  хват  статус  активен  контракт до"
    // (колонки разделены двумя и более пробелами; при записи колонки выравниваются по ширине)
    std::string toString() const;

    // Дописывает игрока в конец players.txt, а его сезоны (с номером игрока) - в конец seasons.txt.
    // runtime_error, если файл не открылся.
    void appendToFile(const std::string& playersPath, const std::string& seasonsPath) const;

    // Заголовок и строка таблицы для вывода команды в консоль или файл.
    static std::string tableHeader();
    std::string tableRow() const;       // для полей, которых у типа нет (очки у вратаря), печатает "-"

    // Фабрика: разбирает строку players.txt и возвращает new Goalie или new Skater по полю «амплуа».
    // Владельцем объекта становится вызывающий. invalid_argument при неверной строке.
    static Player* fromString(const std::string& line);
};

// ============================================================================
// Skater - полевой игрок
// ============================================================================

class Skater : public Player {
public:
    int goals;                              // итог по сезонам
    int assists;                            // итог по сезонам
    SkaterSeason* seasons;                  // динамический массив сезонов по возрастанию года
    int seasonsCapacity;                    // на сколько сезонов выделена память

    Skater();
    Skater(int number, const std::string& surname, const std::string& name,
           const Date& birthDate, int height, int weight,
           Hand hand, Status status, bool active, const Date& contractEnd);
    // Массив сезонов выделяется динамически, поэтому нужны деструктор и глубокое копирование
    // (копирование Skater происходит в Team::find и Team::sort).
    Skater(const Skater& other);
    Skater& operator=(const Skater& other);
    ~Skater() override;

    int points() const;                     // голы + передачи за карьеру
    double pointsPerGame() const;           // очки за игру (0, если игр нет)

    // Добавляет сезон и прибавляет его значения к итогам (игры, штраф, голы, передачи).
    // Когда место в массиве кончается, память увеличивается вдвое (новый массив, копирование, delete[]).
    // invalid_argument, если год не больше года предыдущего сезона.
    void addSeason(const SkaterSeason& season);
    int bestSeason() const;                 // номер сезона с наибольшим числом очков (0, если сезонов нет)

    // Рейтинг = очки за игру.
    double rating() const override;
    double seasonRating(int n) const override;
    int seasonYear(int n) const override;
    std::string seasonToString(int i) const override;
    void addSeasonFromString(const std::string& text) override;
    std::string dynamicsText(int first, int second) const override;
    bool hasField(Field field) const override;       // + Goals, Assists, Points
    double fieldNumber(Field field) const override;
    std::string fieldText(Field field) const override;
};

// ============================================================================
// Goalie - вратарь
// ============================================================================

class Goalie : public Player {
public:
    int minutes;                            // минуты на льду, итог по сезонам
    int shots;                              // броски по воротам, итог по сезонам
    int goalsAgainst;                       // пропущенные шайбы, итог по сезонам
    int shutouts;                           // «сухие» матчи (SO), итог по сезонам
    GoalieSeason* seasons;                  // динамический массив сезонов по возрастанию года
    int seasonsCapacity;                    // на сколько сезонов выделена память

    Goalie();
    Goalie(int number, const std::string& surname, const std::string& name,
           const Date& birthDate, int height, int weight,
           Hand hand, Status status, bool active, const Date& contractEnd);
    // Динамический массив: деструктор и глубокое копирование, как у Skater.
    Goalie(const Goalie& other);
    Goalie& operator=(const Goalie& other);
    ~Goalie() override;

    double gaa() const;                     // GAA за карьеру: пропущенные * 60 / минуты
    double savePercent() const;             // SV% за карьеру, в процентах (91.44)

    // Добавляет сезон и прибавляет его значения к итогам. Ошибки - как у Skater::addSeason.
    void addSeason(const GoalieSeason& season);
    int bestSeason() const;                 // номер сезона с наибольшим SV% (0, если сезонов нет)

    // Рейтинг = SV% - GAA * 5.
    double rating() const override;
    double seasonRating(int n) const override;
    int seasonYear(int n) const override;
    std::string seasonToString(int i) const override;
    void addSeasonFromString(const std::string& text) override;
    std::string dynamicsText(int first, int second) const override;
    bool hasField(Field field) const override;       // + Gaa, SavePercent, Shutouts
    double fieldNumber(Field field) const override;
    std::string fieldText(Field field) const override;
};

// ============================================================================
// Team - команда
// ============================================================================

class Team {
private:
    Player* players[MAX_PLAYERS];           // команда владеет объектами и удаляет их в деструкторе
    int count;                              // сколько мест занято: players[0..count-1]

    // Один шаг рекурсивного поиска. criteria - описание уже применённых условий (для заголовка в файле).
    Team findStep(const std::string& criteria) const;

    // Спрашивает «Сохранить результат в файл? (д/н)». При «да» спрашивает имя файла
    // (Enter - defaultFile) и дописывает в него заголовок title и таблицу команды.
    void askSave(const std::string& title, const char* defaultFile) const;

    // Проходит ли игрок условие «поле операция значение». Игрок без поля не проходит.
    // invalid_argument, если значение нельзя разобрать (например, не число).
    static bool matches(const Player& player, Field field, Op op, const std::string& value);

    // Для сортировки: стоит ли a раньше b по полю. Игрок без поля считается «больше» любого.
    static bool comesBefore(const Player& a, const Player& b, Field field, bool ascending);

public:
    Team();
    ~Team();
    Team(const Team&) = delete;                 // копировать команду целиком нельзя
    Team& operator=(const Team&) = delete;
    Team(Team&& other) noexcept;                // передача владения (результат find/sort возвращается по значению)
    Team& operator=(Team&& other) noexcept;

    // ---- Состав ----

    // Добавляет игрока; команда становится владельцем указателя.
    // invalid_argument - номер уже занят, out_of_range - команда заполнена (MAX_PLAYERS).
    void add(Player* player);
    // Удаляет игрока с этим номером и освобождает память. invalid_argument, если такого нет.
    void removeByNumber(int number);
    // Игрок с этим номером или nullptr.
    Player* getByNumber(int number) const;
    int size() const;                           // количество игроков (count)
    // Игрок по индексу 0..size()-1. out_of_range при выходе за границы.
    Player& operator[](int index) const;

    // ---- Интерактивные операции ----

    // Поиск: выбор поля по номеру, операции и значения; создаёт НОВУЮ команду из копий
    // подходящих игроков (копия создаётся по амплуа: вратарь -> Goalie, полевой -> Skater),
    // выводит её таблицей. Если найдено хоть что-то, спрашивает «Искать ещё в результате? (д/н)»:
    // «да» - рекурсивно ищет в результате, «нет» - спрашивает про сохранение в файл
    // (по умолчанию DEFAULT_SEARCH_FILE) и возвращает результат.
    Team find() const;

    // Сортировка: выбор поля и направления; создаёт НОВУЮ команду из копий всех игроков,
    // отсортированную по полю (игроки без этого поля - в конце), выводит таблицей,
    // спрашивает про сохранение в файл (по умолчанию DEFAULT_SORT_FILE) и возвращает результат.
    Team sort() const;

    // Изменение поля: выбор игрока по номеру, выбор редактируемого поля из списка,
    // ввод нового значения. Показывает обновлённую строку игрока и спрашивает
    // «Сохранить изменения в файлы? (д/н)»; при «да» вызывает saveToFile.
    void edit(const std::string& playersPath, const std::string& seasonsPath);

    // Подбор замены для игрока с этим номером: кандидаты - тот же тип (вратарь или полевой), статус «в строю»,
    // без самого игрока; топ-3 по rating() с пометкой «основной» (active) или «резерв».
    // invalid_argument, если игрока нет.
    void suggestReplacement(int number) const;

    // ---- Вывод ----

    // Таблица команды (tableHeader + tableRow на каждого игрока + строка «ВСЕГО: N» с количеством игроков).
    // Один метод для консоли и для файла.
    void print(std::ostream& out = std::cout) const;

    // ---- Файлы ----

    // Читает players.txt (игроки создаются через Player::fromString), затем seasons.txt:
    // строка "номер  ..." передаётся игроку с этим номером через addSeasonFromString.
    // Пустые строки и строки, начинающиеся с '#', пропускаются.
    // runtime_error - файл не открылся; invalid_argument - неверная строка (в тексте ошибки номер строки).
    void loadFromFile(const std::string& playersPath, const std::string& seasonsPath);

    // Перезаписывает оба файла текущим составом.
    void saveToFile(const std::string& playersPath, const std::string& seasonsPath) const;
};

#endif // HOCKEY_H
