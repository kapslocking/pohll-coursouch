#import "listings.typ": format-listing

#show figure.where(kind: table): set block(breakable: false)

#let id(s) = text(
  s.replace("::", "::\u{200b}")
   .replace("<", "<\u{200b}")
   .replace("(", "(\u{200b}"),
)

#let file-table(caption, cols, head, left-cols: (), size: 8.5pt, ..rows) = figure(
  table(
    columns: cols,
    inset: (x: 2.5pt, y: 3.5pt),
    stroke: 0.5pt,
    align: (col, row) => if row == 0 or not left-cols.contains(col) { center + horizon } else { left + horizon },
    table.header(repeat: true, ..head.map(h => text(size: size)[*#h*])),
    ..rows.pos().map(r => text(size: size, r))
  ),
  caption: caption,
  kind: table,
)

#let header-code(path) = {
  block(width: 100%, breakable: true, above: 6pt, below: 6pt, {
    set par(first-line-indent: 0pt, justify: false, leading: 0.48em)
    show raw: set text(font: ("DejaVu Sans Mono", "Liberation Mono"), size: 9.5pt)
    raw(format-listing(read(path)), lang: "cpp", block: true)
  })
}

= Функциональное проектирование

== Структура входных и выходных данных

В данном подразделе определяются источники, форматы и ограничения данных, используемых программой на этапах ввода, оперативной обработки и долговременного хранения. Предметная область охватывает шесть конкретных игровых амплуа хоккейной команды: вратари (Goalie), левые защитники (LeftDefender), правые защитники (RightDefender), центральные нападающие (CenterForward), левые нападающие (LeftForward) и правые нападающие (RightForward).

В качестве основных структур хранения и обработки данных в оперативной памяти применяются: шесть типизированных двусвязных деков #id("Deque<T>") с двунаправленными итераторами #id("DequeIterator<T>") и #id("ConstDequeIterator<T>") для раздельного хранения объектов каждого амплуа по значению, шесть собственных стеков #id("Stack<UndoRecord<T>>") для пошаговой отмены операций добавления, редактирования и удаления, класс собственных шаблонных алгоритмов Algorithms, а также контейнеры стандартной библиотеки #id("std::vector<T>") (формирование выборок при сортировке, поиске лучших/худших игроков и подборе замены) и #id("std::deque<std::string>") (кольцевой журнал выполненных действий объемом до #id("MAX_HISTORY") записей).

Входные данные программы формируются из двух источников:
+ Пользовательский ввод с клавиатуры. Включает выбор пунктов диалогового меню #id("Menu<T>") (целые числа от 0 до количества пунктов меню), игровой номер хоккеиста (от 1 до 99, уникальный в пределах всей команды), строковые поля фамилии и имени длиной до 40 символов (латинские буквы и дефис), календарные даты рождения и окончания контракта в формате #id("ДД.ММ.ГГГГ") (дата рождения не может находиться в будущем), антропометрические показатели (рост от 100 до 250 см, вес от 40 до 200 кг), хват клюшки (Left, Right), статус готовности (Ready, Injured, Suspended), признак активности (Yes, No) и показатели сезонной статистики (год начала сезона от 1950 до 2100, игры, минуты, броски, пропущенные шайбы и «сухие» матчи для вратарей; игры, шайбы, передачи, показатель полезности, блокированные броски, победные шайбы, вбрасывания и штрафные минуты для полевых игроков). Валидация выполняется функциями пространства имен Input с генерацией исключения InputException при нарушении формата или диапазона.
+ Файловый ввод. Включает шесть текстовых файлов состава по амплуа (#id("players_goalies.txt"), #id("players_left_defenders.txt"), #id("players_right_defenders.txt"), #id("players_center_forwards.txt"), #id("players_left_forwards.txt"), #id("players_right_forwards.txt")), сводный текстовый файл состава #id("players.txt"), связанный по игровому номеру файл сезонной статистики #id("seasons.txt"), бинарный файл команды #id("team.bin") с сигнатурой заголовка HCKY, а также по-ролевые текстовые и бинарные файлы отдельных деков (#id("deque_*.txt"), #id("deque_*.bin") с сигнатурой HDEQ). Поля в текстовых файлах разделяются пробелами, пустые строки и строки комментариев с символом «\#» пропускаются; при нарушении целостности строки генерируется исключение FileException с указанием файла и номера строки. Вычисляемые показатели (возраст, дни до конца контракта, очки, коэффициент надежности GAA, процент отраженных бросков, процент выигранных вбрасываний и рейтинг эффективности) в текстовых файлах состава не дублируются и рассчитываются динамически.

Выходными данными системы являются:
- экранный вывод: форматированные таблицы игроков выбранного амплуа с выровненными столбцами и итоговой строкой «TOTAL: N», результаты подбора замены, ранжированные списки лучших/худших игроков и лента журнала операций
- файлы состава и сезонов (#id("players_*.txt"), #id("players.txt"), #id("seasons.txt"), #id("team.bin"), #id("deque_*.txt"), #id("deque_*.bin")): перезапись актуализированного состояния команды и отдельных деков после модификации данных
- файлы текстовых отчетов выборки, сортировки и сводного состава (#id("search_result.txt"), #id("sorted_result.txt"), #id("team_report.txt")): заголовок с названием роли, условиями отбора или ключом сортировки, датой формирования и выровненной таблицей игроков
- файл динамики рейтинга игрока #id("dinamika_<Фамилия>_<Номер>.txt"): таблица сравнения сезонных показателей хоккеиста за два выбранных сезона с расчетом прироста или снижения рейтинга

Макеты и примеры наполнения входных и выходных файлов информационной системы приведены в таблицах @tab-in-players -- @tab-out-binary.

#file-table(
  [Структура и пример наполнения входных файлов состава по амплуа (#id("players_*.txt"), #id("players.txt"))],
  (0.45fr, 1.05fr, 0.95fr, 1.15fr, 1.45fr, 0.6fr, 0.55fr, 0.7fr, 0.95fr, 0.65fr, 1.15fr),
  ("No", "Surname", "Name", "BirthDate", "Position", "Hgt", "Wgt", "Hand", "Status", "Active", "ContractEnd"),
  left-cols: (1, 2, 4),
  size: 7.8pt,
  [1], [Lobanov], [Artem], [11.01.2001], [Goalie], [186], [88], [Right], [Ready], [Yes], [30.06.2028],
  [4], [Karpov], [Ilya], [17.02.1995], [LeftDefender], [192], [97], [Left], [Ready], [Yes], [31.12.2026],
  [44], [Zhukov], [Denis], [08.11.2000], [RightDefender], [190], [94], [Right], [Ready], [Yes], [30.06.2027],
  [19], [Fedorov], [Alexei], [14.08.1994], [CenterForward], [187], [92], [Right], [Ready], [Yes], [31.03.2027],
  [17], [Orlov], [Ivan], [14.03.1999], [LeftForward], [184], [86], [Left], [Ready], [Yes], [30.06.2028],
  [28], [Titov], [Sergei], [22.04.1996], [RightForward], [190], [95], [Left], [Ready], [Yes], [31.12.2026],
) <tab-in-players>

#file-table(
  [Структура и пример наполнения входного файла #id("seasons.txt") (записи вратарей)],
  (0.7fr, 0.9fr, 0.9fr, 1.1fr, 1.1fr, 1.2fr, 1.1fr),
  ("No", "Year", "Games", "Minutes", "Shots", "GoalsAgainst", "Shutouts"),
  size: 8.8pt,
  [1], [2024], [18], [1020], [470], [47], [1],
  [1], [2025], [18], [1050], [490], [44], [1],
  [30], [2025], [40], [2350], [1050], [84], [5],
) <tab-in-seasons-goalie>

#file-table(
  [Структура и пример наполнения входного файла #id("seasons.txt") (записи защитников)],
  (0.65fr, 0.85fr, 0.85fr, 0.85fr, 0.95fr, 1.05fr, 1.15fr, 0.95fr),
  ("No", "Year", "Games", "Goals", "Assists", "PlusMinus", "BlockedShots", "PIM"),
  size: 8.8pt,
  [4], [2023], [62], [6], [25], [42], [145], [40],
  [21], [2024], [44], [8], [10], [17], [72], [12],
  [44], [2023], [64], [5], [22], [50], [175], [48],
) <tab-in-seasons-def>

#file-table(
  [Структура и пример наполнения входного файла #id("seasons.txt") (записи нападающих)],
  (0.55fr, 0.75fr, 0.75fr, 0.75fr, 0.85fr, 0.65fr, 0.85fr, 0.8fr, 0.95fr, 0.95fr, 0.75fr),
  ("No", "Year", "Games", "Goals", "Assists", "+/-", "SOG", "GWG", "FOWon", "FOTotal", "PIM"),
  size: 8pt,
  [11], [2023], [58], [22], [18], [0], [485], [14], [1790], [3140], [20],
  [19], [2023], [63], [28], [33], [0], [575], [20], [1980], [3370], [14],
  [17], [2023], [60], [18], [24], [0], [540], [15], [0], [0], [22],
) <tab-in-seasons-fwd>

#file-table(
  [Структура и пример наполнения выходного файла отчета #id("search_result.txt") (аналогично #id("sorted_result.txt") и #id("team_report.txt"))],
  (0.42fr, 1.0fr, 0.9fr, 1.35fr, 0.52fr, 0.55fr, 0.52fr, 0.65fr, 0.78fr, 0.6fr, 1.1fr, 0.52fr, 0.55fr, 0.72fr),
  ("No", "Surname", "Name", "Position", "Age", "Hgt", "Wgt", "Hand", "Status", "Act.", "ContractEnd", "GP", "PTS", "Rating"),
  left-cols: (1, 2, 3),
  size: 7.3pt,
  [9], [Volkov], [Maksim], [CenterForward], [30], [181], [82], [Right], [Ready], [Yes], [30.04.2027], [167], [83], [0.50],
  [11], [Zakharov], [Kirill], [CenterForward], [27], [178], [80], [Right], [Ready], [Yes], [30.06.2027], [178], [130], [0.73],
  [19], [Fedorov], [Alexei], [CenterForward], [32], [187], [92], [Right], [Ready], [Yes], [31.03.2027], [185], [182], [0.98],
) <tab-out-search>

#file-table(
  [Структура и пример наполнения выходного файла динамики рейтинга #id("dinamika_Orlov_17.txt")],
  (1.4fr, 0.95fr, 0.8fr, 0.8fr, 0.95fr, 0.85fr, 0.95fr, 1.2fr),
  ("Игрок (амплуа)", "Сезон", "Games", "Goals", "Assists", "Points", "Rating", "Изменение"),
  left-cols: (0,),
  size: 8.5pt,
  [\#17 Orlov Ivan (LF)], [2024/25], [62], [21], [27], [48], [0.77], [--],
  [\#17 Orlov Ivan (LF)], [2025/26], [58], [25], [31], [56], [0.97], [+0.19],
) <tab-out-dynamics>

#file-table(
  [Структура выходного бинарного файла состава команды #id("team.bin") (и файлов деков #id("deque_*.bin"))],
  (1.2fr, 1.0fr, 0.85fr, 2.3fr),
  ("Поле записи", "Тип C++", "Размер", "Назначение и формат"),
  left-cols: (0, 3),
  size: 8.8pt,
  [magic], [#id("char[4]")], [4 байта], [Сигнатура формата файла («HCKY» для команды, «HDEQ» для дека роли)],
  [version], [#id("std::uint32_t")], [4 байта], [Версия бинарного протокола сериализации (значение 1)],
  [total], [#id("std::uint32_t")], [4 байта], [Общее количество сериализованных записей игроков],
  [posTag + record], [#id("int + T")], [переменный], [Код амплуа Position и бинарный образ игрока со всеми его сезонами (#id("writeBinary"))],
) <tab-out-binary>

Основной собственной структурой данных, через которую программа хранит состав по ролям в оперативной памяти, является шаблонный двусвязный дек #id("Deque<T>") с классом узла #id("DequeNode<T>") и внешними двунаправленными итераторами #id("DequeIterator<T>") и #id("ConstDequeIterator<T>"). Дек поддерживает вставку и удаление элементов с обоих концов и по произвольному индексу/итератору, индексацию с контролем границ, сравнение, семантику копирования и перемещения. Ниже приведены заголовочные файлы #id("deque.h") и #id("iterator.h"):

#header-code("src/deque.h")

#header-code("src/iterator.h")

Для хранения истории отменяемых операций по каждой роли используется собственный шаблонный стек на динамическом массиве #id("Stack<T>") (#id("stack.h")), а для обобщенного линейного поиска, подсчета, обхода и сортировки через итераторы -- класс шаблонных алгоритмов Algorithms (#id("algorithms.h")):

#header-code("src/stack.h")

#header-code("src/algorithms.h")

Реализации всех методов шаблонных классов #id("Deque<T>"), #id("DequeNode<T>"), #id("DequeIterator<T>"), #id("ConstDequeIterator<T>"), #id("Stack<T>") и Algorithms вынесены из заголовочных файлов в соответствующие файлы #id("deque.cpp"), #id("iterator.cpp"), #id("stack.cpp") и #id("algorithms.cpp"), подключаемые в модулях инстанцирования.

== Разработка диаграммы классов

Диаграмма классов приложения приведена в приложении @app-class-diagram. В основе архитектуры системы лежат пять взаимосвязанных групп типов:
- четырехуровневая иерархия игроков и классы статистики: базовый абстрактный класс Player (уровень 1), конкретный класс вратаря Goalie и абстрактный класс полевого игрока FieldPlayer (уровень 2), абстрактные классы защитника Defender и нападающего Forward (уровень 3), пять конкретных классов игровых амплуа четвертого уровня (LeftDefender, RightDefender, CenterForward, LeftForward, RightForward), а также классы Date, SkaterSeason и GoalieSeason
- собственные шаблонные структуры данных и алгоритмы: двусвязный дек #id("Deque<T>") с узлом #id("DequeNode<T>") и итераторами #id("DequeIterator<T>"), #id("ConstDequeIterator<T>"), стек #id("Stack<T>") и класс алгоритмов Algorithms
- подсистема управления командой и отмены действий: класс Team, объединяющий шесть деков по амплуа, шесть стеков #id("Stack<UndoRecord<T>>") и журнал #id("std::deque<std::string>"), а также шаблонный класс снимка операции #id("UndoRecord<T>") с перечислением UndoKind
- иерархия файлового ввода-вывода: базовый класс File и шаблонные производные классы #id("TextFile<T>") и #id("BinaryFile<T>") для текстовой и бинарной сериализации деков
- иерархия исключений и пользовательский интерфейс: базовый класс AppException (от #id("std::exception")) с наследниками InputException, FileException, ContainerException, пространство имен валидации Input и шаблонный класс консольного меню #id("Menu<T>") с пунктом #id("MenuItem<T>")

== Описание классов

Ниже приведено описание классов программы: для каждого класса указаны его назначение, основные поля, методы и соответствующий заголовочный файл (#id(".h")). Полный исходный код всех модулей представлен в приложении @app-listing.

=== Иерархия игроков и сезонной статистики

Класс Date (#id("date.h")) представляет календарную дату и обеспечивает проверку корректности дня, месяца и високосного года, строковое преобразование, бинарный ввод-вывод и операции сравнения. Поля класса: day, month, year. Методы класса: #id("getDay()"), #id("getMonth()"), #id("getYear()"), #id("set()"), #id("isValid()"), #id("toString()"), #id("fromString()"), #id("today()"), #id("toDays()"), #id("writeBinary()"), #id("readBinary()") и операторы сравнения и потокового ввода-вывода.

Классы SkaterSeason и GoalieSeason (#id("seasons.h")) инкапсулируют статистику одного сезона полевого игрока (поля year, games, goals, assists, penaltyMinutes; метод расчета очков #id("points()")) и вратаря (поля year, games, minutes, shots, goalsAgainst, shutouts; методы расчета коэффициента надежности #id("gaa()") и процента отраженных бросков #id("savePercent()")).

#header-code("src/date.h")

#header-code("src/seasons.h")

Класс Player (#id("player.h")) -- абстрактный базовый класс хоккеиста первого уровня наследования, определяющий общие атрибуты личной карточки и полиморфный интерфейс статистики, сериализации и табличного вывода.

Поля класса Player:
- number, surname, name, birthDate, position -- игровой номер, фамилия, имя, дата рождения и игровое амплуа
- height, weight, hand, status, active, contractEnd -- рост, вес, хват клюшки, статус готовности, признак участия в активном составе и дата окончания контракта
- games, penaltyMinutes, seasonsCount -- суммарное число игр, штрафных минут и количество учтенных сезонов

Методы класса Player:
- геттеры и валидирующие сеттеры личных полей, универсальный метод изменения поля #id("setField()")
- #id("age()"), #id("daysToContractEnd()") -- расчет текущего возраста и числа дней до истечения контракта
- #id("rating()"), #id("seasonRating()"), #id("seasonYear()"), #id("seasonToString()"), #id("addSeasonFromString()"), #id("removeSeason()"), #id("dynamicsText()") -- чисто виртуальные методы расчета рейтинга и работы с сезонами
- #id("hasField()"), #id("fieldNumber()"), #id("fieldText()") -- виртуальный интерфейс унифицированной фильтрации и сортировки по любому полю перечисления Field
- #id("write()"), #id("read()"), #id("writeBinary()"), #id("readBinary()"), #id("toString()"), #id("appendToFile()"), #id("tableHeader()"), #id("tableRow()"), #id("ratingChange()") -- текстовая и бинарная сериализация, форматирование таблиц и расчет динамики рейтинга

#header-code("src/player.h")

Классы второго уровня наследования -- конкретный класс вратаря Goalie (#id("goalie.h")) и абстрактный класс полевого игрока FieldPlayer (#id("field_player.h")). Класс Goalie хранит поля minutes, shots, goalsAgainst, shutouts и вектор сезонов #id("std::vector<GoalieSeason> seasons"), вычисляет показатели #id("gaa()"), #id("savePercent()") и рейтинг вратаря #id("rating()"). Класс FieldPlayer хранит поля goals, assists и вектор #id("std::vector<SkaterSeason> seasons"), реализует расчет очков #id("points()"), средней результативности за матч #id("pointsPerGame()"), добавление и удаление сезонов (#id("addSeason()"), #id("removeSeason()"), #id("operator+=()")).

#header-code("src/goalie.h")

#header-code("src/field_player.h")

Абстрактные классы третьего уровня наследования -- защитник Defender (#id("defender.h"), поля plusMinus и blockedShots, учет показателя полезности в формуле #id("rating()")) и нападающий Forward (#id("forward.h"), поля shotsOnGoal и gameWinningGoals, реализация #id("rating()") и #id("dynamicsText()")).

#header-code("src/defender.h")

#header-code("src/forward.h")

Конкретные классы четвертого уровня наследования (#id("positions.h")) фиксируют конечные игровые амплуа: LeftDefender и RightDefender наследуют Defender; LeftForward и RightForward наследуют Forward; класс CenterForward дополнительно хранит статистику вбрасываний (поля faceoffsWon, faceoffsTotal, методы #id("setFaceoffs()") и #id("faceoffWinPercent()")).

#header-code("src/positions.h")

=== Управление составом команды и отмена операций

Шаблонный класс #id("UndoRecord<T>") (#id("undo.h")) хранит снимок состояния для отката операции над деком #id("Deque<T>"): тип операции kind (перечисление UndoKind: Add, Remove, Edit), целевой номер игрока targetNumber, резервную копию объекта snapshot типа T и текстовое описание description для журнала. Фабричные методы #id("makeAdd()"), #id("makeRemove()"), #id("makeEdit()") формируют запись соответствующего вида, а метод #id("apply()") восстанавливает прежнее состояние дека.

#header-code("src/undo.h")

Класс Team (#id("team.h")) является центральным управляющим классом приложения.

Поля класса Team:
- goalies, leftDefenders, rightDefenders, centerForwards, leftForwards, rightForwards -- шесть типизированных контейнеров #id("Deque<T>") для каждого игрового амплуа
- goalieUndo, leftDefenderUndo, rightDefenderUndo, centerForwardUndo, leftForwardUndo, rightForwardUndo -- шесть стеков отмены #id("Stack<UndoRecord<T>>")
- actionHistory -- двусторонняя очередь #id("std::deque<std::string>") журнала выполненных действий

Методы класса Team:
- #id("addToRole()"), #id("removeFromRole()"), #id("editInRole()"), #id("addSeasonInRole()"), #id("removeSeasonInRole()"), #id("undoRole()") -- шаблонные операции модификации состава выбранной роли с проверкой уникальности номера #id("hasNumber()"), сохранением снимка в стек отмены и записью в журнал #id("recordHistory()")
- #id("findInRole()"), #id("findStepInDeque()"), #id("sortRole()"), #id("findBestWorstInRole()"), #id("suggestReplacementInRole()"), #id("showRatingChangeInRole()") -- рекурсивная фильтрация, сортировка через #id("Algorithms::sort()"), поиск лучших/худших игроков через алгоритмы STL, подбор замены и анализ динамики рейтинга
- #id("loadAllRoleFiles()"), #id("loadFromFile()"), #id("saveToFile()"), #id("loadFromBinary()"), #id("saveToBinary()"), #id("saveReportToFile()"), #id("print()"), #id("printRole()"), #id("printHistory()") -- пакетный и одиночный файловый ввод-вывод в текстовом и бинарном режимах и формирование отчетов

#header-code("src/team.h")

=== Файловый ввод-вывод

Иерархия классов модуля #id("file_manager.h") инкапсулирует работу с файловой системой. Базовый класс File хранит путь filePath и предоставляет методы #id("openRead()"), #id("openWrite()"), #id("exists()"), #id("readLines()"), #id("writeText()") с генерацией FileException при ошибках открытия или записи. Производные шаблонные классы #id("TextFile<T>") и #id("BinaryFile<T>") реализуют методы #id("save()") и #id("load()") (а также #id("append()") для текстового файла) для сохранения и загрузки типизированного дека #id("Deque<T>").

#header-code("src/file_manager.h")

=== Обработка исключений и консольный интерфейс

Иерархия пользовательских исключений (#id("exceptions.h")) строится от базового класса AppException (наследует #id("std::exception"), хранит числовой код ошибки code и строку описания message, переопределяет #id("what()") и оператор вывода) и включает три специализированных класса: InputException (поле field -- имя некорректного атрибута), FileException (поля filename и line -- путь к файлу и номер строки с ошибкой) и ContainerException (поле index -- проблемный индекс или ключ контейнера).

#header-code("src/exceptions.h")

Шаблонный класс диалогового меню #id("Menu<T>") со структурой пункта #id("MenuItem<T>") (#id("menu.h")) связывает текстовые заголовки пунктов с действиями #id("std::function<void(T&)>") над целевым объектом target (хранит пункты в собственном динамическом массиве items с автоматическим расширением #id("grow()") и реализует правило пяти), обеспечивая безопасный циклический выбор и перехват пользовательских исключений в методах #id("runOnce()") и #id("run()"). Функции пространства имен Input в файле #id("input.h") реализуют разбор строк, проверку диапазонов и защищенный консольный ввод чисел, строк и логических ответов.

#header-code("src/menu.h")

#header-code("src/input.h")
