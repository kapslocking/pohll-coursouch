# Шпаргалка и спецификация по исключениям (`exceptions.h` / `exceptions.cpp`)

Документ описывает устройство и работу иерархии исключений в проекте ([src/exceptions.h](../src/exceptions.h), [src/exceptions.cpp](../src/exceptions.cpp)).

---

## 1. Иерархия классов и коды ошибок

```text
std::exception (стандартный класс C++)
 └── AppException (коды 1..299: code, message[128])
      ├── InputException     (коды 1..99:   + field[64])
      ├── FileException      (коды 100..199: + filename[128], line)
      └── ContainerException (коды 200..299: + index)
```

| Класс | Назначение | Свои поля | Геттеры |
|---|---|---|---|
| `AppException` | Базовое исключение приложения | `int code`, `char message[MSG_SIZE]` (`128`) | `getCode()`, `what()` |
| `InputException` | Ошибки ввода и валидации данных | `char field[FIELD_NAME_SIZE]` (`64`) | `getField()` + унаследованные |
| `FileException` | Ошибки открытия, чтения и записи файлов | `char filename[FILE_NAME_SIZE]` (`128`), `int line` | `getFilename()`, `getLine()` + унаследованные |
| `ContainerException` | Ошибки `Deque`, `Stack`, итераторов и поиска | `int index` | `getIndex()` + унаследованные |

---

## 2. Как это работает внутри

1. **Фиксированные массивы `char[]` вместо `std::string`:**
   - В классах исключений не используют `std::string`, потому что при `throw` и копировании исключения `std::string` может попытаться выделить память в куче и выбросить `std::bad_alloc` во время обработки другого исключения (что приведёт к `std::terminate()`).
   - Вместо этого строки хранятся в массивах фиксированного размера (`MSG_SIZE = 128`, `FIELD_NAME_SIZE = 64`, `FILE_NAME_SIZE = 128`).

2. **Безопасное копирование `copyBounded`:**
   - Внутренняя функция в [src/exceptions.cpp](../src/exceptions.cpp) копирует строку через `std::strncpy(..., dstSize - 1)` и **всегда** ставит `'\0'` в последний байт `dst[dstSize - 1]`.
   - Если передать `nullptr`, запишет пустую строку `""` и не упадёт.
   - Если строка длиннее буфера (например, >= 128 символов), она аккуратно обрежется без переполнения буфера.

3. **Конструктор копирования и `operator=` у `AppException`:**
   - Нужны, чтобы при копировании объекта исключения массив `message` корректно переносился в новый объект (а в `operator=` есть защита от самоприсваивания `if (this != &other)`).

4. **`what() const noexcept override`:**
   - Переопределяет виртуальный метод `std::exception::what()`, возвращая `message`.
   - `noexcept` здесь обязателен по стандарту C++: базовый `std::exception::what()` объявлен как `noexcept`, и наследник не может ослабить эту гарантию.

5. **Дружественный `operator<<`:**
   - Выводит исключение в поток в едином формате:
     ```text
     [Error #<code>] <message>
     ```

---

## 3. Как правильно выбрасывать и ловить (`throw` / `catch`)

### Выброс исключения
```cpp
throw InputException(12, "number", "Expected integer in range 1..99");
throw FileException(101, "data/players.txt", 14, "Cannot open file");
throw ContainerException(201, -1, "Pop from empty stack");
```

### Перехват исключения
Всегда ловите исключения **по константной ссылке (`const ...&`)** и ставьте **частные классы выше базового**:

```cpp
try
{
    // код, который может выбросить исключение
}
catch (const InputException& ex)
{
    std::cerr << ex << " (field: " << ex.getField() << ")\n";
}
catch (const FileException& ex)
{
    std::cerr << ex << " (file: " << ex.getFilename()
              << ", line: " << ex.getLine() << ")\n";
}
catch (const ContainerException& ex)
{
    std::cerr << ex << " (index: " << ex.getIndex() << ")\n";
}
catch (const AppException& ex)
{
    // поймает любое другое AppException
    std::cerr << ex << "\n";
}
catch (const std::exception& ex)
{
    // страховка на случай стандартных исключений (например, std::bad_alloc)
    std::cerr << "Standard error: " << ex.what() << "\n";
}
```

> **Почему именно по ссылке `const AppException&`, а не по значению `AppException`?**
> При передаче по значению происходит **срезка (object slicing)**: если выброшен `FileException`, а `catch (AppException ex)` ловит по значению, поля `filename` и `line` обрежутся. По ссылке `const AppException&` срезки нет, и `ex.what()` сработает полиморфно.

> **Почему частные `catch` должны быть выше `AppException`?**
> Блоки `catch` проверяются сверху вниз. Если поставить `catch (const AppException&)` первым, он перехватит и `InputException`, и `FileException`, и до нижних `catch` управление никогда не дойдёт.

---

## 4. Чек-лист граничных случаев (QA)

- **`nullptr` в аргументах (`msg`, `fieldName`, `filePath`)**: не вызывает падения, записывается пустая строка `""`.
- **Строка длиннее буфера (`>= 128` или `>= 64` символов)**: обрезается по границе буфера с гарантированным `'\0'` на конце.
- **Ловля через `std::exception&`**: `ex.what()` вернёт `message` благодаря `override`, так как `AppException` публично наследуется от `std::exception`.
- **Порядок `catch` в вызывающем коде**: конкретный класс -> `AppException` -> `std::exception`.
