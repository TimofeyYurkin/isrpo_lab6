# Документация `bmp_watermark`

## Обзор

Консольная программа накладывает 24-битный BMP-водяной знак на несжатое BMP-изображение и сохраняет новый файл.

## Состав проекта

- `src/main.cpp` — точка входа и сценарий обработки.
- `src/args` — параметры командной строки.
- `src/bytes` — числа в порядке little-endian.
- `src/bmp` — загрузка, сохранение и пиксели BMP.
- `src/watermark` — смешивание и размещение знака.
- `src/output` — сообщения пользователю.
- `tests` — модульные тесты.

## `args`

### `Parse`
```cpp
std::expected<Options, Error> Parse(int argc, const char* const* argv);
```
**Описание:** разбирает пути к файлам, `--position` и `--alpha`.

**Принимает:** `argc` — количество аргументов; `argv` — массив аргументов.

**Возвращает:** `Options` при успехе или `Error` при неверных параметрах.

## `bytes`

Функции читают и записывают числа в порядке little-endian.

### `Read1B`
```cpp
std::expected<std::uint8_t, Error> Read1B(std::istream& input);
```
**Описание:** читает один байт.

**Принимает:** `input` — входной поток.

**Возвращает:** число или ошибку конца потока.

### `Read2B`
```cpp
std::expected<std::uint16_t, Error> Read2B(std::istream& input);
```
**Описание:** читает два байта.

**Принимает:** `input` — входной поток.

**Возвращает:** число или ошибку чтения.

### `Read4B`
```cpp
std::expected<std::uint32_t, Error> Read4B(std::istream& input);
```
**Описание:** читает четыре байта.

**Принимает:** `input` — входной поток.

**Возвращает:** число или ошибку чтения.

### `Read8B`
```cpp
std::expected<std::uint64_t, Error> Read8B(std::istream& input);
```
**Описание:** читает восемь байт.

**Принимает:** `input` — входной поток.

**Возвращает:** число или ошибку чтения.

### `Write1B`
```cpp
std::expected<void, Error> Write1B(std::ostream& output, std::uint8_t value);
```
**Описание:** записывает один байт.

**Принимает:** `output` — выходной поток; `value` — записываемое число.

**Возвращает:** успех или ошибку записи.

### `Write2B`
```cpp
std::expected<void, Error> Write2B(std::ostream& output, std::uint16_t value);
```
**Описание:** записывает два байта.

**Принимает:** `output` — выходной поток; `value` — записываемое число.

**Возвращает:** успех или ошибку записи.

### `Write4B`
```cpp
std::expected<void, Error> Write4B(std::ostream& output, std::uint32_t value);
```
**Описание:** записывает четыре байта.

**Принимает:** `output` — выходной поток; `value` — записываемое число.

**Возвращает:** успех или ошибку записи.

### `Write8B`
```cpp
std::expected<void, Error> Write8B(std::ostream& output, std::uint64_t value);
```
**Описание:** записывает восемь байт.

**Принимает:** `output` — выходной поток; `value` — записываемое число.

**Возвращает:** успех или ошибку записи.

## `bmp::Image`

Хранит пиксели в порядке сверху вниз. Поддерживается только несжатый 24-битный BMP.

### `Create`
```cpp
static std::expected<Image, Error> Create(std::int32_t width,
                                          std::int32_t height,
                                          Pixel fill = {});
```
**Описание:** создаёт заполненное изображение.

**Принимает:** `width`, `height` — размеры в пикселях; `fill` — начальный цвет.

**Возвращает:** изображение или ошибку недопустимых размеров.

### `Load`
```cpp
static std::expected<Image, Error> Load(const std::filesystem::path& path);
```
**Описание:** загружает BMP из файла.

**Принимает:** `path` — путь к BMP-файлу.

**Возвращает:** изображение или ошибку файла либо формата.

### `Save`
```cpp
std::expected<void, Error> Save(const std::filesystem::path& path) const;
```
**Описание:** сохраняет изображение в BMP.

**Принимает:** `path` — путь к результирующему файлу.

**Возвращает:** успех или ошибку записи.

### `width`
```cpp
std::int32_t width() const;
```
**Описание:** получает ширину изображения.

**Принимает:** ничего.

**Возвращает:** ширину в пикселях.

### `height`
```cpp
std::int32_t height() const;
```
**Описание:** получает высоту изображения.

**Принимает:** ничего.

**Возвращает:** высоту в пикселях.

### `bits_per_pixel`
```cpp
std::uint16_t bits_per_pixel() const;
```
**Описание:** получает глубину цвета.

**Принимает:** ничего.

**Возвращает:** количество бит на пиксель.

### `At`
```cpp
Pixel At(std::int32_t x, std::int32_t y) const;
```
**Описание:** читает пиксель по координатам.

**Принимает:** `x`, `y` — координаты в границах изображения.

**Возвращает:** копию пикселя.

### `Set`
```cpp
void Set(std::int32_t x, std::int32_t y, Pixel pixel);
```
**Описание:** заменяет пиксель по координатам.

**Принимает:** `x`, `y` — координаты в границах изображения; `pixel` — новый цвет.

**Возвращает:** ничего.

## `watermark`

### `IsValidAlpha`
```cpp
bool IsValidAlpha(double alpha);
```
**Описание:** проверяет допустимость прозрачности.

**Принимает:** `alpha` — значение прозрачности.

**Возвращает:** `true`, если `alpha` находится в диапазоне от `0` до `1`.

### `BlendPixel`
```cpp
bmp::Pixel BlendPixel(bmp::Pixel original, bmp::Pixel mark, double alpha);
```
**Описание:** смешивает цвет исходного пикселя и знака.

**Принимает:** `original` — исходный пиксель; `mark` — пиксель знака; `alpha` — прозрачность.

**Возвращает:** смешанный пиксель.

### `ApplyWatermark`
```cpp
std::expected<void, Error> ApplyWatermark(bmp::Image& base,
                                          const bmp::Image& mark,
                                          const Settings& settings = {});
```
**Описание:** накладывает знак на `base` справа внизу или по центру.

**Принимает:** `base` — изменяемое изображение; `mark` — знак; `settings` — положение и прозрачность.

**Возвращает:** успех либо ошибку прозрачности или размера.

## `output`

### `PrintUsage`
```cpp
void PrintUsage(std::ostream& stream, std::string_view program);
```
**Описание:** печатает справку.

**Принимает:** `stream` — поток вывода; `program` — имя программы.

**Возвращает:** ничего.

### `PrintArgsError`
```cpp
void PrintArgsError(std::ostream& stream, const args::Error& error);
```
**Описание:** печатает ошибку параметров.

**Принимает:** `stream` — поток вывода; `error` — ошибка разбора.

**Возвращает:** ничего.

### `PrintFileError`
```cpp
void PrintFileError(std::ostream& stream, FileRole role,
                    const std::filesystem::path& path, bmp::Error error);
```
**Описание:** печатает ошибку работы с файлом.

**Принимает:** `stream` — поток вывода; `role` — назначение файла; `path` — путь; `error` — ошибка BMP.

**Возвращает:** ничего.

### `PrintWatermarkError`
```cpp
void PrintWatermarkError(std::ostream& stream, watermark::Error error);
```
**Описание:** печатает ошибку наложения.

**Принимает:** `stream` — поток вывода; `error` — ошибка наложения.

**Возвращает:** ничего.

### `PrintLoaded`
```cpp
void PrintLoaded(std::ostream& stream, FileRole role,
                 const std::filesystem::path& path, const bmp::Image& image);
```
**Описание:** печатает сведения о загруженном изображении.

**Принимает:** `stream` — поток вывода; `role` — назначение; `path` — путь; `image` — изображение.

**Возвращает:** ничего.

### `PrintSuccess`
```cpp
void PrintSuccess(std::ostream& stream, const std::filesystem::path& path);
```
**Описание:** сообщает об успешном сохранении.

**Принимает:** `stream` — поток вывода; `path` — путь к результату.

**Возвращает:** ничего.

## Точка входа

### `main`
```cpp
int main(int argc, char* argv[]);
```
**Описание:** запускает обработку изображения.

**Принимает:** `argc`, `argv` — аргументы командной строки.

**Возвращает:** `0` при успехе, `1` при ошибке файла или обработки, `2` при ошибке параметров.
