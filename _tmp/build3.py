# -*- coding: utf-8 -*-
import copy, re
from xml.sax.saxutils import escape
from docx import Document
from docx.shared import Cm
from docx.oxml import parse_xml
from docx.oxml.ns import qn, nsdecls

SRC = r"C:\Users\YahorKapshul\study\pnajavoo\lab2\Отчет_ЛР2_Капшуль_ЕА.docx"
OUT = r"C:\Users\YahorKapshul\study\pnajavoo\lab3\Отчет_ЛР3_Капшуль_ЕА.docx"
L3 = r"C:\Users\YahorKapshul\study\pnajavoo\lab3" + "\\"
TMP = r"C:\Users\YahorKapshul\study\pnajavoo\coursouch\_tmp" + "\\"

doc = Document(SRC)
body = doc.element.body
sect = body.find(qn("w:sectPr"))
W = nsdecls("w")

# ---------- title page: edit in place ----------
paras = list(body.iterchildren(qn("w:p")))


def set_text(p, old, new):
    for t in p.iter(qn("w:t")):
        if old in t.text:
            t.text = t.text.replace(old, new)
            return True
    raise SystemExit("no text " + old)


set_text(paras[5], "№\u00a02", "№\u00a03")
set_text(paras[7], "Тема: «Изучение механизмов перегрузки операций в языке C++»", "Тема: «Наследование»")
var = copy.deepcopy(paras[7])
for t in var.iter(qn("w:t")):
    t.text = "Вариант\u00a05"
var.find(qn("w:pPr")).find(qn("w:spacing")).set(qn("w:before"), "100")
paras[7].addnext(var)
idx = [i for i, p in enumerate(paras) if "Минск" in "".join(t.text or "" for t in p.iter(qn("w:t")))][0]
for p in paras[idx - 2:idx]:
    p.find(qn("w:pPr")).find(qn("w:spacing")).set(qn("w:before"), "600")
for p in paras[idx + 1:]:
    body.remove(p)

# ---------- helpers ----------
TNR = '<w:rFonts w:eastAsia="Times New Roman" w:ascii="Times New Roman" w:hAnsi="Times New Roman"/>'
MONO = '<w:rFonts w:eastAsia="Consolas" w:ascii="Consolas" w:hAnsi="Consolas"/>'


def add(xml):
    el = parse_xml(xml)
    sect.addprevious(el)
    return el


def run(text, sz=24, b=False, i=False, font="tnr"):
    f = TNR if font == "tnr" else MONO
    return ('<w:r><w:rPr>%s%s%s<w:sz w:val="%d"/><w:szCs w:val="%d"/></w:rPr><w:t xml:space="preserve">%s</w:t></w:r>'
            % (f, "<w:b/><w:bCs/>" if b else "", "<w:i/><w:iCs/>" if i else "", sz, sz, escape(text)))


def heading(text, first=False, after=380):
    pb = "" if first else "<w:pageBreakBefore/>"
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/>%s<w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="0" w:after="%d"/><w:jc w:val="center"/></w:pPr>%s</w:p>'
        % (W, pb, after, run(text, 28, True)))


def sub(text):
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:keepNext/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="120" w:after="100"/><w:jc w:val="left"/></w:pPr>%s</w:p>'
        % (W, run(text, 24, True)))


def body_p(text, after=180):
    runs = ""
    for part in re.split(r"(\*\*.+?\*\*)", text):
        if part.startswith("**"):
            runs += run(part[2:-2], 24, True)
        elif part:
            runs += run(part, 24)
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="0" w:after="%d"/><w:ind w:firstLine="420" w:left="0" w:right="0"/><w:jc w:val="both"/></w:pPr>%s</w:p>'
        % (W, after, runs))


def bullets(items):
    for k, t in enumerate(items):
        after = 180 if k == len(items) - 1 else 60
        add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="0" w:after="%d"/><w:ind w:left="700" w:hanging="280"/><w:jc w:val="both"/></w:pPr>%s%s</w:p>'
            % (W, after, run("• ", 24), run(t, 24)))


def block(lines, sz=18, line=300, left=300, right=200):
    n = len(lines)
    for k, ln in enumerate(lines):
        r = run(ln, sz, font="mono") if ln else ""
        keep = "<w:keepNext/>" if (n <= 45 and k < n - 1) else ""
        add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:keepLines/>%s<w:shd w:fill="F2F4F6" w:val="clear"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="%d" w:before="0" w:after="0"/><w:ind w:left="%d" w:right="%d"/><w:jc w:val="left"/><w:rPr>%s<w:sz w:val="%d"/><w:szCs w:val="%d"/></w:rPr></w:pPr>%s</w:p>'
            % (W, keep, line, left, right, MONO, sz, sz, r))
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:spacing w:before="0" w:after="0"/><w:rPr><w:sz w:val="12"/></w:rPr></w:pPr></w:p>' % W)


def caption(text):
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="60" w:after="180"/><w:jc w:val="center"/></w:pPr>%s</w:p>'
        % (W, run(text, 24)))


def table_caption(text):
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:keepNext/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="60" w:after="80"/><w:jc w:val="left"/></w:pPr>%s</w:p>'
        % (W, run(text, 24)))


def picture(path, width_cm):
    p = doc.add_paragraph()
    pel = p._p
    sect.addprevious(pel)
    ppr = parse_xml('<w:pPr %s><w:pStyle w:val="Normal"/><w:keepNext/><w:bidi w:val="0"/><w:spacing w:before="120" w:after="60"/><w:jc w:val="center"/></w:pPr>' % W)
    old = pel.find(qn("w:pPr"))
    if old is not None:
        pel.remove(old)
    pel.insert(0, ppr)
    p.add_run().add_picture(path, width=Cm(width_cm))


def table(header, rows, widths_cm, sz=20, bold_first_col=False, center_cols=()):
    tw = [int(w * 567) for w in widths_cm]
    grid = "".join('<w:gridCol w:w="%d"/>' % w for w in tw)

    def cell(text, w, hdr=False, bold=False, center=False):
        shd = '<w:shd w:val="clear" w:color="auto" w:fill="F2F4F6"/>' if hdr else ""
        jc = "center" if (center or hdr) else "left"
        px = ""
        for ln in text.split("\n"):
            px += ('<w:p><w:pPr><w:pStyle w:val="Normal"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="260" w:before="30" w:after="30"/><w:jc w:val="%s"/></w:pPr>%s</w:p>'
                   % (jc, run(ln, sz, hdr or bold)))
        return '<w:tc><w:tcPr><w:tcW w:w="%d" w:type="dxa"/>%s<w:vAlign w:val="center"/></w:tcPr>%s</w:tc>' % (w, shd, px)

    b = '<w:%s w:val="single" w:sz="4" w:space="0" w:color="000000"/>'
    borders = "<w:tblBorders>" + "".join(b % n for n in ("top", "left", "bottom", "right", "insideH", "insideV")) + "</w:tblBorders>"
    x = ('<w:tbl %s><w:tblPr><w:tblW w:w="%d" w:type="dxa"/><w:jc w:val="center"/>%s<w:tblLayout w:type="fixed"/>'
         '<w:tblCellMar><w:left w:w="80" w:type="dxa"/><w:right w:w="80" w:type="dxa"/></w:tblCellMar></w:tblPr><w:tblGrid>%s</w:tblGrid>'
         % (W, sum(tw), borders, grid))
    x += '<w:tr><w:trPr><w:cantSplit/><w:tblHeader/></w:trPr>' + "".join(cell(h, tw[i], hdr=True) for i, h in enumerate(header)) + "</w:tr>"
    for r in rows:
        x += '<w:tr><w:trPr><w:cantSplit/></w:trPr>' + "".join(
            cell(c, tw[i], bold=(bold_first_col and i == 0), center=(i in center_cols)) for i, c in enumerate(r)) + "</w:tr>"
    x += "</w:tbl>"
    add(x)
    add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:spacing w:before="0" w:after="0"/><w:rPr><w:sz w:val="16"/></w:rPr></w:pPr></w:p>' % W)


# ---------- console transcript ----------
T = open(TMP + "out3.txt", encoding="utf8").read().split("\n")
if T and T[-1] == "":
    T.pop()


def find(prefix, start=0):
    for i in range(start, len(T)):
        if T[i].startswith(prefix):
            return i
    raise SystemExit("not found " + prefix)


i_menu1 = find("1 - table")
i_tbl1 = find("> 1")
i_det = find("> 2")
i_ed1 = find("> 3")
i_tbl2 = find("> 1", i_ed1)
i_add = find("> 4")
i_tbl3 = find("> 1", i_add)
i_stat = find("> 5")
i_exit = find("> 0")


def strip_lead(b):
    while b and b[0] == "":
        b = b[1:]
    return b


ctor_block = T[:i_menu1 - 1]
# every chunk starts with the blank line + menu header line + prompt line of its menu choice
tbl1_block = strip_lead(T[i_tbl1 - 2:i_det - 2])
det_block = strip_lead(T[i_det - 2:i_ed1 - 2])
edit_block = strip_lead(T[i_ed1 - 2:i_tbl2 - 2])
tbl2_block = strip_lead(T[i_tbl2 - 2:i_add - 2])
add_block = strip_lead(T[i_add - 2:i_tbl3 - 2])
tbl3_block = strip_lead(T[i_tbl3 - 2:i_stat - 2])
stat_block = strip_lead(T[i_stat - 2:i_exit - 2])
exit_block = strip_lead(T[i_exit - 2:])


def src(name):
    return open(L3 + name, encoding="utf8").read().replace("\t", "    ").rstrip("\n").split("\n")


# =====================================================================
# ВВЕДЕНИЕ
# =====================================================================
heading("ВВЕДЕНИЕ", first=True)
sub("Цель работы")
body_p("Изучить механизм наследования в C++ и получить практические навыки построения иерархии классов: использовать виртуальные методы и виртуальные деструкторы, хранить объекты разных классов в одном массиве указателей на базовый класс, применять операторы приведения типов и оператор typeid.")
sub("Задание")
body_p("**Вариант 5.** Построить иерархию классов «транспортное средство» → «грузовой» (например, самосвал) и «пассажирский» (например, автобусы, троллейбусы). По схеме варианта базовым классом является «Транспортное средство» (Vehicle). От него наследуются «Грузовой» (CargoVehicle) и «Пассажирский» (PassengerVehicle). Грузовой имеет потомка «Самосвал» (DumpTruck), а пассажирский — двух потомков: «Автобус» (Bus) и «Троллейбус» (Trolleybus).", after=100)
body_p("Общие требования к работе:", after=60)
bullets([
    "каждый класс иерархии содержит конструктор по умолчанию, конструктор с параметрами и деструктор; конструкторы и деструкторы выводят сообщения в консоль, чтобы было видно, в каком порядке объекты создаются и удаляются (удаление идёт в порядке, обратном созданию);",
    "для каждого класса перегружены операторы ввода и вывода, для всех полей предусмотрены методы чтения и записи (геттеры и сеттеры);",
    "иерархия имеет три уровня наследования, в каждом классе — одна-две собственные характеристики;",
    "использовать наработки предыдущих работ: класс String из лабораторной работы 2 для текстовых полей и проверенный ввод чисел из лабораторной работы 1;",
    "все объекты выводятся в виде таблицы; шапка таблицы выводится отдельным методом, тело таблицы — отдельным;",
    "пользователь может изменить выбранный параметр выбранного объекта: программа сама спрашивает, какой параметр менять;",
    "все написанные методы должны использоваться в программе;",
    "показать применение static_cast, dynamic_cast и typeid;",
    "работа с файлами в этой лабораторной не используется.",
])
sub("Средства реализации")
body_p("Программа написана на C++17 и собрана компилятором g++ (MinGW-w64, UCRT64) командой g++ -std=c++17 -Wall -Wextra -o lab3.exe main.cpp Menu.cpp Vehicle.cpp String.cpp utils.cpp. Классы иерархии объявлены в шести заголовочных файлах — по одному на класс, сгруппированных по уровням наследования, — а их реализация находится в Vehicle.cpp. Строки хранятся классом String из лабораторной работы 2 (файлы String.h и String.cpp перенесены с двумя отличиями: убрана функция runMenu, которая в этой работе не нужна, и в операторе () подстроки индексы явно приведены к std::size_t при сравнении с длиной). Логика меню вынесена в Menu.h и Menu.cpp, функции проверенного ввода чисел — в utils.h и utils.cpp.")
sub("Состав программы")
body_p("В main.cpp создаётся массив из 32 указателей на Vehicle и заполняется восемью стартовыми объектами: по одному Vehicle, CargoVehicle и PassengerVehicle, два DumpTruck, два Bus и один Trolleybus. Затем в цикле вызываются функции меню из Menu.cpp: таблица объектов, подробный вывод через operator<<, изменение поля, добавление нового объекта, статистика с приведениями типов и выход. При выходе функция deleteAll() удаляет объекты в обратном порядке и печатает счётчики созданных и удалённых объектов.")

# =====================================================================
# 1 ТЕОРИЯ
# =====================================================================
heading("1 ТЕОРЕТИЧЕСКИЕ СВЕДЕНИЯ")
sub("1.1 Наследование")
body_p("Наследование позволяет построить новый класс на основе существующего: производный класс получает поля и методы базового и добавляет собственные. Отношение «является» (грузовой — это транспортное средство) выражается открытым наследованием class Derived : public Base. При закрытом (private) и защищённом (protected) наследовании открытые члены базового класса становятся недоступными снаружи, поэтому они описывают «реализован через», а не «является», и для иерархии типов не подходят.")
sub("1.2 Конструкторы и деструкторы в иерархии")
body_p("При создании объекта сначала выполняется конструктор самого верхнего базового класса, затем конструкторы промежуточных классов и в конце — конструктор самого класса. Параметры базовому конструктору передаются в списке инициализации производного. Деструкторы вызываются строго в обратном порядке: сначала производного класса, затем его предков. Поэтому при создании самосвала в консоли виден порядок Vehicle → CargoVehicle → DumpTruck, а при удалении — DumpTruck → CargoVehicle → Vehicle.")
sub("1.3 Виртуальные функции и деструкторы")
body_p("Если метод объявлен виртуальным, то вызов через указатель или ссылку на базовый класс выбирает версию по фактическому типу объекта (позднее связывание). Это делает возможным полиморфный массив Vehicle*, в котором лежат объекты разных классов. Ключевое слово override заставляет компилятор проверить, что метод действительно переопределяет виртуальный метод предка.")
body_p("Деструктор базового класса, у которого есть виртуальные функции, должен быть виртуальным. Иначе delete через указатель на базовый класс вызовет только деструктор Vehicle, и часть объекта (например, строка fuelType у автобуса) не будет разрушена — это неопределённое поведение. Виртуальный деструктор гарантирует, что при удалении по указателю Vehicle* вызовется цепочка деструкторов от самого производного класса вверх.")
sub("1.4 Приведения типов и RTTI")
body_p("static_cast выполняет преобразование, допустимое на этапе компиляции: числовые типы, приведение вверх и вниз по иерархии. Нисходящее приведение указателя static_cast не проверяет: если объект на самом деле другого класса, получится неверный указатель. dynamic_cast работает только с полиморфными типами, проверяет фактический тип во время выполнения и для указателей возвращает nullptr при неудаче (для ссылок бросает std::bad_cast). Он успешен и для самого класса, и для любого его потомка. reinterpret_cast просто переосмысливает набор битов и для безопасной работы с иерархией не применяется; const_cast снимает или добавляет const.")
body_p("Оператор typeid(выражение) возвращает объект std::type_info с описанием типа; для полиморфного объекта он определяет динамический тип, поэтому typeid(*p) == typeid(Bus) истинно только для объекта именно класса Bus, а не его потомков.")

# =====================================================================
# 2 ХОД РАБОТЫ
# =====================================================================
heading("2 ХОД РАБОТЫ")
sub("2.1 Иерархия классов")
body_p("Иерархия содержит шесть классов и три уровня наследования: Vehicle → CargoVehicle → DumpTruck и Vehicle → PassengerVehicle → Bus / Trolleybus. Каждому классу соответствует свой заголовочный файл. Диаграмма показывает собственные поля и методы каждого класса.")
picture(TMP + "class_diagram3.png", 16.4)
caption("Рисунок 1 – Диаграмма классов варианта 5")
sub("2.2 Структура файлов")
bullets([
    "Vehicle.h — уровень 1: базовый класс Vehicle и операторы << и >>;",
    "CargoVehicle.h, PassengerVehicle.h — уровень 2: классы CargoVehicle и PassengerVehicle, каждый включает Vehicle.h;",
    "DumpTruck.h, Bus.h, Trolleybus.h — уровень 3: DumpTruck включает CargoVehicle.h, Bus и Trolleybus включают PassengerVehicle.h;",
    "Vehicle.cpp — реализация всех шести классов (подключает все заголовки), вывод таблицы, вспомогательные функции форматирования;",
    "String.h, String.cpp — класс String из лабораторной работы 2;",
    "utils.h, utils.cpp — функции readInt, readPositiveInt и readPositiveDouble с повторным запросом при неверном вводе;",
    "Menu.h, Menu.cpp — меню: printMenu(), handleChoice(), deleteAll(); внутри Menu.cpp находятся showDetails(), editMenu(), createByType() и printStatistics() с приведениями типов; константа MAX_ITEMS объявлена в Menu.h;",
    "main.cpp — полиморфный массив, создание восьми стартовых объектов и цикл меню.",
])
sub("2.3 Классы и поля")
body_p("Каждый класс добавляет к унаследованным полям от одной до двух собственных. Все поля закрытые, доступ к ним — через геттеры и сеттеры.", after=100)
table_caption("Таблица 1 – Классы иерархии и их поля")
table(["Класс", "Родитель", "Поля", "Назначение"], [
    ["Vehicle", "—", "brand: String\nyear: int\ncreated, destroyed: static int", "марка и год выпуска; общие счётчики созданных и удалённых объектов"],
    ["CargoVehicle", "Vehicle", "loadCapacity: double", "грузоподъёмность, т"],
    ["PassengerVehicle", "Vehicle", "seats: int", "число пассажирских мест"],
    ["DumpTruck", "CargoVehicle", "bodyVolume: double", "объём кузова, м³"],
    ["Bus", "PassengerVehicle", "fuelType: String", "вид топлива"],
    ["Trolleybus", "PassengerVehicle", "voltage: int", "напряжение контактной сети, В"],
], [3.3, 3.3, 5.0, 5.7], bold_first_col=True)
sub("2.4 Виртуальные методы")
body_p("Базовый класс объявляет набор виртуальных методов, а производные переопределяют те из них, где есть что добавить. Благодаря этому код таблицы, вывода и редактирования написан один раз в Vehicle и не знает о конкретных потомках.", after=100)
table_caption("Таблица 2 – Виртуальные методы и их переопределения")
table(["Метод", "Vehicle", "Cargo", "Passenger", "DumpTruck", "Bus", "Trolleybus"], [
    ["~Vehicle()", "задан", "+", "+", "+", "+", "+"],
    ["typeName()", "задан", "+", "+", "+", "+", "+"],
    ["loadText()", "задан", "+", "–", "–", "–", "–"],
    ["seatsText()", "задан", "–", "+", "–", "–", "–"],
    ["featureText()", "задан", "–", "–", "+", "+", "+"],
    ["print(), read()", "задан", "+", "+", "+", "+", "+"],
    ["fieldCount(), fieldName(), editField()", "задан", "+", "+", "+", "+", "+"],
], [5.0, 1.8, 1.7, 2.2, 2.3, 1.5, 2.8], center_cols=(1, 2, 3, 4, 5, 6))
body_p("Знак «+» означает, что метод переопределён в классе, «–» — что используется версия предка. Методы typeName(), loadText(), seatsText() и featureText() возвращают текст для столбцов таблицы: название типа, грузоподъёмность, число мест и особенность. Для столбцов, не относящихся к классу, базовая версия возвращает «-». Методы print() и read() выводят и вводят поля объекта; каждый класс вызывает версию предка и затем обрабатывает только собственное поле, например DumpTruck::print() вызывает CargoVehicle::print() и дописывает объём кузова.")
sub("2.5 Конструкторы, деструкторы и счётчики")
body_p("В каждом классе есть конструктор по умолчанию (Vehicle() задаёт марку Unknown и год 0, остальные поля обнуляются или получают значение Unknown) и конструктор с параметрами, который передаёт марку и год в конструктор предка через список инициализации. Каждый конструктор и деструктор пишет в консоль строку вида [ctor] … или [dtor] …, по которой видно порядок вызовов.")
body_p("Статические поля created и destroyed принадлежат Vehicle: конструкторы Vehicle увеличивают первое, деструктор — второе. Поскольку любой объект иерархии содержит подобъект Vehicle, каждый объект учитывается ровно один раз. Статические методы getCreated() и getDestroyed() выводятся в конце работы программы, и совпадение чисел показывает, что утечек нет. Копирование и присваивание Vehicle запрещены (= delete): копия исказила бы счётчики и не нужна для задачи.")
sub("2.6 Вывод таблицы")
body_p("За таблицу отвечают три метода Vehicle. Статический printHeader() выводит верхнюю границу, названия столбцов и разделитель. Метод printRow(out, number) выводит одну строку; значения столбцов он получает от виртуальных typeName(), loadText(), seatsText() и featureText(), поэтому для каждого объекта строка формируется по его фактическому классу. Статический printTable(items, count, out) вызывает шапку, затем printRow() для каждого элемента массива и закрывающую границу. Ширины столбцов хранятся в одном массиве в Vehicle.cpp.")
sub("2.7 Изменение выбранного параметра")
body_p("Для редактирования используется тройка виртуальных методов. fieldCount() возвращает число изменяемых полей: в Vehicle их два, в каждом производном классе — на одно больше, чем у предка. fieldName(i) возвращает название поля: если номер меньше числа полей предка, вопрос передаётся предку, иначе возвращается название собственного поля. editField(i) работает так же, но запрашивает у пользователя новое значение и вызывает нужный сеттер. В Menu.cpp функция editMenu() выводит объект, перечисляет поля по fieldName(), считывает номер и вызывает editField(). Таким образом меню одинаково работает для любого класса.")
sub("2.8 Ввод и вывод, проверка данных")
body_p("Для всей иерархии перегружена одна пара операторов: operator<<(ostream&, Vehicle&) печатает название типа и вызывает виртуальный print(), operator>>(istream&, Vehicle&) вызывает виртуальный read(). Отдельные перегрузки для каждого класса не нужны и даже вредны: оператор выбирается по статическому типу аргумента, и для объекта Bus, переданного как Vehicle&, сработал бы оператор базового класса.")
body_p("Числа вводятся функциями из utils.cpp: readInt, readPositiveInt и readPositiveDouble повторяют запрос, пока введено не число или не положительное значение, а при конце входного потока завершают программу. Строки считываются через operator>> класса String, который читает строку целиком, с пробелами, и не принимает строки длиннее 80 символов — тогда значение остаётся прежним.")
sub("2.9 Приведения типов и typeid")
body_p("Статистика в printStatistics() (Menu.cpp) обходит массив указателей Vehicle* и использует приведения типов:", after=60)
bullets([
    "dynamic_cast<CargoVehicle*> успешен для CargoVehicle и DumpTruck, поэтому по нему считаются все грузовые объекты и суммируется грузоподъёмность через getLoadCapacity();",
    "dynamic_cast<PassengerVehicle*> успешен для PassengerVehicle, Bus и Trolleybus; по нему суммируются места через getSeats();",
    "typeid(*item) == typeid(CargoVehicle) считает объекты именно класса CargoVehicle, без самосвалов, а typeid(*item) == typeid(Bus) — только автобусы;",
    "static_cast<double>(totalSeats) переводит целую сумму в вещественное число, чтобы среднее число мест не округлялось до целого.",
])
sub("2.10 Меню программы")
body_p("Цикл в main.cpp выводит меню функцией printMenu(), читает пункт функцией readInt и передаёт его в handleChoice(). Пункты: 1 — таблица, 2 — подробный вывод всех объектов через operator<<, 3 — изменение поля (номер объекта, затем номер поля), 4 — добавление объекта (тип от 1 до 6, затем ввод полей через operator>>), 5 — статистика, 0 — выход. При добавлении объект создаётся конструктором по умолчанию (в консоли видна цепочка конструкторов), после чего его поля вводятся пользователем. При выходе deleteAll() удаляет объекты от последнего к первому через delete по указателю Vehicle*; виртуальный деструктор вызывает всю цепочку деструкторов, после чего печатаются счётчики.")

# =====================================================================
# 3 РЕЗУЛЬТАТЫ
# =====================================================================
heading("3 РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ")
body_p("Программа запущена с восемью стартовыми объектами. Последовательно проверены создание объектов, таблица, подробный вывод, изменение полей (в том числе ввод неверного значения), добавление троллейбуса, статистика и удаление. Ниже приведён фактический вывод консольной программы; значения, введённые пользователем, показаны сразу после приглашения.")
sub("Создание стартовых объектов")
block(ctor_block)
body_p("Для каждого объекта сначала вызывается конструктор Vehicle, затем конструкторы промежуточных классов и последним — конструктор самого класса. У самосвала BelAZ цепочка такая: Vehicle → CargoVehicle → DumpTruck.")
sub("Таблица и подробный вывод")
block(tbl1_block)
block(det_block)
sub("Изменение поля")
body_p("Изменены грузоподъёмность самосвала BelAZ (объект 4, поле 3), год выпуска объекта 1 (сначала введено недопустимое значение -5, программа повторила запрос) и вид топлива автобуса Volvo (объект 7, поле 4).", after=100)
block(edit_block)
body_p("Таблица после изменения:", after=100)
block(tbl2_block)
sub("Добавление объекта")
body_p("Выбран тип 6 (Trolleybus). Сначала сработала цепочка конструкторов по умолчанию, затем введены марка, год, число мест и напряжение. Новый объект появился в таблице девятой строкой.", after=100)
block(add_block)
block(tbl3_block)
sub("Статистика и приведения типов")
block(stat_block)
body_p("Грузовых объектов с учётом потомков три (MAN и два самосвала), но ровно CargoVehicle только один; суммарная грузоподъёмность 12,5 + 45 + 15 = 72,5 т. Пассажирских с потомками пять (Gazelle, два автобуса и два троллейбуса), автобусов два, всего мест 12 + 45 + 52 + 40 + 48 = 197, в среднем 39,4.")
sub("Выход и удаление объектов")
block(exit_block)
body_p("Объекты удаляются от девятого к первому, а внутри каждого — от самого производного класса к Vehicle. Счётчик в сообщении Vehicle показывает, что удалено 9 объектов из 9 созданных.")
sub("Проверенные результаты")
bullets([
    "Порядок конструкторов (от базового к производному) и деструкторов (в обратном порядке) совпадает с теорией.",
    "Таблица строится одним вызовом printTable(); для объектов разных классов незаполненные столбцы отмечены прочерком.",
    "Меню изменения показывает разный набор полей для Vehicle, DumpTruck и Bus, хотя код editMenu() один.",
    "Неверное значение (-5) отвергается с повторным запросом, значение не применяется до корректного ввода.",
    "dynamic_cast и typeid различают «класс и его потомки» и «ровно этот класс»: 3 против 1 для CargoVehicle.",
    "Created и destroyed совпадают (9 и 9), утечек объектов нет.",
])

# =====================================================================
# ЗАКЛЮЧЕНИЕ
# =====================================================================
heading("ЗАКЛЮЧЕНИЕ")
body_p("В ходе лабораторной работы по варианту 5 построена иерархия из шести классов: Vehicle, CargoVehicle, PassengerVehicle, DumpTruck, Bus и Trolleybus. У каждого класса есть конструктор по умолчанию, конструктор с параметрами, виртуальный деструктор, геттеры и сеттеры; конструкторы и деструкторы пишут в консоль, поэтому порядок создания и удаления объектов виден в явном виде.")
body_p("На практике закреплено, что конструкторы выполняются от базового класса к производному, а деструкторы — наоборот, и что без виртуального деструктора удаление объекта по указателю на базовый класс было бы некорректным. Виртуальные методы typeName(), loadText(), seatsText() и featureText() позволили вывести всю разнородную коллекцию одной таблицей, а fieldCount(), fieldName() и editField() — дать единое меню редактирования для всех классов.")
body_p("Полиморфный массив Vehicle* оказался удобным способом работать с объектами разных классов через общий интерфейс. Операторы ввода и вывода достаточно перегрузить один раз для базового класса и делегировать работу виртуальным методам. С помощью dynamic_cast и typeid удалось отличить грузовые объекты вместе с потомками от объектов точно класса CargoVehicle, а static_cast использован для безопасного числового преобразования при вычислении среднего.")
sub("Исходные файлы")
body_p("Vehicle.h, CargoVehicle.h, PassengerVehicle.h, DumpTruck.h, Bus.h, Trolleybus.h, Vehicle.cpp, Menu.h, Menu.cpp, main.cpp, utils.h, utils.cpp (полные тексты приведены в приложении А); String.h и String.cpp — класс String из лабораторной работы 2.")

# =====================================================================
# ПРИЛОЖЕНИЕ А
# =====================================================================
heading("ПРИЛОЖЕНИЕ А", after=60)
add('<w:p %s><w:pPr><w:pStyle w:val="Normal"/><w:bidi w:val="0"/><w:spacing w:lineRule="auto" w:line="300" w:before="0" w:after="380"/><w:jc w:val="center"/></w:pPr>%s</w:p>'
    % (W, run("Листинги программы", 28, True)))
body_p("Класс String взят из лабораторной работы 2 и здесь не повторяется.")
for n, title in [("Vehicle.h", "Листинг А.1 – Vehicle.h (уровень 1)"),
                 ("CargoVehicle.h", "Листинг А.2 – CargoVehicle.h (уровень 2)"),
                 ("PassengerVehicle.h", "Листинг А.3 – PassengerVehicle.h (уровень 2)"),
                 ("DumpTruck.h", "Листинг А.4 – DumpTruck.h (уровень 3)"),
                 ("Bus.h", "Листинг А.5 – Bus.h (уровень 3)"),
                 ("Trolleybus.h", "Листинг А.6 – Trolleybus.h (уровень 3)"),
                 ("Vehicle.cpp", "Листинг А.7 – Vehicle.cpp"),
                 ("Menu.h", "Листинг А.8 – Menu.h"),
                 ("Menu.cpp", "Листинг А.9 – Menu.cpp"),
                 ("main.cpp", "Листинг А.10 – main.cpp"),
                 ("utils.h", "Листинг А.11 – utils.h"),
                 ("utils.cpp", "Листинг А.12 – utils.cpp")]:
    sub(title)
    block(src(n), sz=14, line=220, left=100, right=0)

doc.save(OUT)
print("saved")
