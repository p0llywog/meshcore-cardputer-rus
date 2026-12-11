# Прошивка Cardputer ADV с поддержкой кириллицы в Windows

Эта инструкция предназначена для **M5Stack Cardputer ADV (ESP32-S3)** и полного dual-образа
`cardputer_adv_dual_cyrillic.bin` из релиза **cyrillic-v1**. Образ содержит автономную клавиатурную
прошивку и Bluetooth companion, и записывается целиком с адреса **`0x0`**.

> Релиз проверен владельцем репозитория на реальном Cardputer ADV. Перед обновлением всё равно
> рекомендуется сделать резервную копию.

## 1. Сохраните данные

Если на устройстве уже установлена эта прошивка, откройте **Settings → Save to SD**. После прошивки
настройки можно восстановить через **Settings → Restore from SD**.

Файл `cardputer_backup.bin` содержит приватный ключ MeshCore. Не передавайте его посторонним и не
оставляйте SD-карту без присмотра.

Если подключён Cap LoRa-1262, перед включением устройства убедитесь, что антенна прикручена:
передача без антенны может повредить радиомодуль.

## 2. Установите esptool

Для последней версии esptool требуется **Python 3.10 или новее**. Во время установки Python включите
**Add Python to PATH**. См. [официальную инструкцию Espressif](https://docs.espressif.com/projects/esptool/en/latest/esp32/installation.html).

Откройте **PowerShell** и выполните:

```powershell
py --version
py -m pip install --upgrade esptool
py -m esptool version
```

Если команда `py` не найдена, попробуйте использовать `python` вместо неё.

## 3. Скачайте и проверьте образ

Скачайте
[`cardputer_adv_dual_cyrillic.bin`](https://github.com/p0llywog/meshcore-cardputer-rus/releases/download/cyrillic-v1/cardputer_adv_dual_cyrillic.bin)
в папку **Загрузки**, затем задайте путь к файлу и проверьте его SHA-256:

```powershell
$firmware = "$env:USERPROFILE\Downloads\cardputer_adv_dual_cyrillic.bin"
(Get-FileHash $firmware -Algorithm SHA256).Hash
```

Ожидаемый результат:

```text
87512DBF1DDB92B6E0578C52FDC9DDBECEA03F089FCA238DF9A6EED06D7F1802
```

Если хеш отличается, не прошивайте файл: удалите его и скачайте заново.

## 4. Переведите Cardputer в download mode

1. Закройте M5Burner, монитор порта PlatformIO и другие программы, которые могут занимать COM-порт.
2. Переведите боковой выключатель Cardputer ADV в **OFF**.
3. Зажмите боковую кнопку **G0**.
4. Удерживая G0, подключите устройство к компьютеру USB-C кабелем **с поддержкой передачи данных**.
5. После включения отпустите G0. Cardputer перейдёт в download mode.

Этот порядок описан в [документации M5Stack Cardputer ADV](https://docs.m5stack.com/en/core/Cardputer-Adv).

Выведите список доступных COM-портов:

```powershell
[System.IO.Ports.SerialPort]::GetPortNames()
```

Укажите порт своего устройства, заменив `COM5` на нужное значение:

```powershell
$port = "COM5"
```

## 5. Запишите прошивку

В том же окне PowerShell выполните:

```powershell
py -m esptool --chip esp32s3 --port $port --baud 460800 write-flash 0x0 $firmware
```

Дождитесь успешного завершения записи и проверки. **Не выполняйте `erase-flash`**: полная очистка
памяти также удалит настройки, контакты и сообщения.

После прошивки отключите и повторно подключите USB-кабель либо перезагрузите устройство.

## 6. Проверьте кириллицу

1. Откройте чат или канал.
2. Нажмите **Ctrl + Пробел**, чтобы переключиться с QWERTY на **ЙЦУКЕН**.
3. В нижней подсказке должен появиться индикатор **RU**.
4. Используйте **Shift** для заглавных букв и проверьте буквы **Ё/ё**.
5. Проверьте чтение входящего русского сообщения, Backspace, отправку и повторное открытие чата
   после перезагрузки.

Ограничение сообщения составляет **160 байт**, поэтому обычно помещается около **80 русских букв**.

## Если возникли ошибки

- **COM-порт не найден:** проверьте USB-кабель, повторите вход в download mode через G0 и посмотрите
  раздел «Порты (COM и LPT)» в Диспетчере устройств Windows.
- **Нет соединения:** закройте программы, использующие порт, проверьте значение `$port` и повторно
  переведите устройство в download mode.
- **Запись обрывается:** попробуйте другой кабель или USB-порт и снизьте скорость до `115200`:

```powershell
py -m esptool --chip esp32s3 --port $port --baud 115200 write-flash 0x0 $firmware
```

Дополнительные рекомендации доступны в [официальном руководстве esptool по диагностике](https://docs.espressif.com/projects/esptool/en/latest/esp32s3/troubleshooting.html).
