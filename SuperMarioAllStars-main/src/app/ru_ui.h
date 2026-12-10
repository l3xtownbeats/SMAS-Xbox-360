#pragma once

#include <cstring>
#include <string>
#include <utility>

// UI-only Russian localization. Game/core/audio data is deliberately not included here.
inline std::string translateRuUi(std::string text) {
  struct Pair { const char* en; const char* ru; };
  static const Pair exact[] = {
    {"Options","Настройки"},{"Achievements","Достижения"},{"Music Player","Музыкальный проигрыватель"},
    {"Credits","Авторы"},{"Quit","Выход"},{"Display","Экран"},{"Graphics","Графика"},
    {"Colour","Цвет"},{"Audio","Звук"},{"Controls","Управление"},{"Paused","Пауза"},
    {"Resume","Продолжить"},{"Press Select In Game","Нажать Select в игре"},{"Save states","Слоты сохранения"},
    {"Slot","Слот"},{"Save State","Сохранить состояние"},{"Load State","Загрузить состояние"},
    {"Game","Игра"},{"Level Select","Выбор уровня"},{"Cheats","Читы"},{"Sound Select","Выбор звука"},
    {"Take Screenshot","Сделать снимок экрана"},{"Reset Game","Перезапустить игру"},
    {"Return to Launcher","Вернуться в главное меню"},{"Quit to Desktop","Выйти на рабочий стол"},
    {"Menu Style","Стиль меню"},{"Storybook","Книжный"},{"Retro","Ретро"},{"Themed Dark","Тёмная тема"},
    {"Classic","Классический"},{"Launcher","Главный экран"},{"Launcher Shows","Что показывать"},
    {"Super Mario All-Stars","Супер Марио Олл-Старс"},{"The Four Games","Четыре игры"},
    {"Game Covers","Обложки игр"},{"Cover Shape","Формат обложек"},{"Fill the Frame","Заполнить рамку"},
    {"Whole Cover","Вся обложка"},{"Custom Background","Свой фон"},{"Choose Background","Выбрать фон"},
    {"Create Covers Folder","Создать папку обложек"},{"Open Covers Folder","Открыть папку обложек"},
    {"Check for Updates","Проверять обновления"},{"Check Now","Проверить сейчас"},{"Checking...","Проверка..."},
    {"Gameplay","Игровой процесс"},{"NES Brick Bounce","Отскок от кирпичей NES"},
    {"Multiplayer","Мультиплеер"},{"Two-Player Co-op","Совместная игра вдвоём"},{"Speed","Скорость"},
    {"Fast Forward","Ускорение"},{"Rewind","Перемотка назад"},{"Hotkeys","Быстрые клавиши"},
    {"Save state","Сохранение состояния"},{"Load state","Загрузка состояния"},
    {"Fast forward (hold)","Ускорение (удерживать)"},{"Screenshot","Снимок экрана"},
    {"Display Mode","Режим экрана"},{"Windowed","В окне"},{"Borderless Fullscreen","Полноэкранный без рамки"},
    {"Exclusive Fullscreen","Эксклюзивный полный экран"},{"Monitor","Монитор"},{"Window Size","Размер окна"},
    {"Aspect Ratio","Соотношение сторон"},{"4:3 (Original)","4:3 (оригинал)"},
    {"16:10 Widescreen","16:10 широкоформатный"},{"16:9 Widescreen","16:9 широкоформатный"},
    {"21:9 Ultrawide","21:9 сверхширокий"},{"Auto (Fill Display)","Авто (по экрану)"},
    {"Pixel Shape","Форма пикселя"},{"CRT (8:7, as on a TV)","ЭЛТ (8:7, как на телевизоре)"},
    {"Square (1:1)","Квадратный (1:1)"},{"Scaling","Масштабирование"},{"Fit","По размеру"},
    {"Integer (Pixel Perfect)","Целочисленное (пиксель в пиксель)"},{"Stretch","Растянуть"},
    {"Re-anchor HUD","Переместить HUD"},{"Dim Wrap-Around Sides","Затемнять боковые области"},
    {"Widescreen Enemies","Враги в широком формате"},{"Original Timing","Оригинальное поведение"},
    {"Active In Full View","Активны во всей области"},{"Side Borders","Боковые поля"},
    {"Black","Чёрные"},{"Blurred Game","Размытая игра"},{"Dark Frame","Тёмная рамка"},
    {"VSync","Вертикальная синхронизация"},{"Black Frame Insertion","Вставка чёрного кадра"},
    {"High Frame Rate","Высокая частота кадров"},{"Show FPS","Показывать FPS"},
    {"Filter","Фильтр"},{"Nearest (Sharp Pixels)","Ближайший (чёткие пиксели)"},
    {"Sharp Bilinear","Резкий билинейный"},{"Smooth (Bilinear)","Сглаживание (билинейное)"},
    {"CRT Scanlines","Строки ЭЛТ"},{"CRT Aperture Grille","Маска ЭЛТ"},{"LCD Grid","Сетка ЖК"},
    {"Slang Shader","Шейдер Slang"},{"Scanline / Effect Strength","Сила эффекта / строк"},
    {"Screen Curvature","Кривизна экрана"},{"Remove Sprite Limit","Убрать ограничение спрайтов"},
    {"Colour Profile","Цветовой профиль"},{"Original","Оригинал"},{"Vivid","Насыщенный"},
    {"CRT Television","Телевизор ЭЛТ"},{"Muted","Приглушённый"},{"Greyscale","Оттенки серого"},
    {"Sepia","Сепия"},{"Pocket (Green)","Портативный (зелёный)"},{"Virtual (Red)","Виртуальный (красный)"},
    {"Night (Warm)","Ночной (тёплый)"},{"Console Accurate","Точная цветопередача"},
    {"Mario's Colours","Цвета Марио"},{"Luigi's Colours","Цвета Луиджи"},{"Classic NES","Классическая NES"},
    {"Fire","Огонь"},{"Ice","Лёд"},{"Shadow","Тень"},{"Gold","Золото"},{"Forest","Лес"},{"Ocean","Океан"},
    {"Brightness","Яркость"},{"Contrast","Контрастность"},{"Saturation","Насыщенность"},{"Gamma","Гамма"},
    {"Colour Temperature","Цветовая температура"},{"Colour Vision Assist","Режим для дальтонизма"},
    {"Protanopia","Протанопия"},{"Deuteranopia","Дейтеранопия"},{"Tritanopia","Тританопия"},
    {"Reset Picture Settings","Сбросить настройки изображения"},{"Volume","Громкость"},
    {"Music Volume","Громкость музыки"},{"Sound Effects Volume","Громкость эффектов"},
    {"Latency","Задержка"},{"Mute When Unfocused","Без звука в фоне"},
    {"Custom Soundtrack (MSU-1)","Своя музыка (MSU-1)"},{"Music Pack","Музыкальный пакет"},
    {"Restart With This Pack","Перезапустить с этим пакетом"},{"Music Pack Volume","Громкость пакета музыки"},
    {"Create MSU-1 Folder","Создать папку MSU-1"},{"Open MSU-1 Folder","Открыть папку MSU-1"},
    {"Player 1 Keyboard","Клавиатура игрока 1"},{"Player 1 Joypad","Геймпад игрока 1"},
    {"Player 2 Keyboard","Клавиатура игрока 2"},{"Player 2 Joypad","Геймпад игрока 2"},
    {"Player 1 Uses","Игрок 1 использует"},{"Player 2 Uses","Игрок 2 использует"},
    {"Select Button","Кнопка Select"},{"Opens Menu","Открывает меню"},
    {"Menu Buttons","Кнопки меню"},{"Bottom Confirms","Подтверждение нижней кнопкой"},
    {"Right Confirms","Подтверждение правой кнопкой"},{"Stick Deadzone","Мёртвая зона стика"},
    {"Touch screen","Сенсорный экран"},{"On-Screen Controls","Экранное управление"},
    {"While Touching","При касании"},{"Always","Всегда"},{"Never","Никогда"},
    {"Controls Opacity","Прозрачность управления"},{"Restore Default Controls","Вернуть управление по умолчанию"},
    {"No cheats available.","Читы недоступны."},{"Disable All Cheats","Отключить все читы"},
    {"Character","Персонаж"},{"Players","Игроки"},{"1 Player","1 игрок"},{"Co-op","Совместно"},
    {"Mario","Марио"},{"Luigi","Луиджи"},{"Toad","Тоад"},{"Peach","Пич"},
    {"Export to CSV","Экспорт в CSV"},{"Play with achievements","Играть с достижениями"},
    {"Turn achievements off","Отключить достижения"},{"Xbox 360 port","Порт для Xbox 360"},
    {"Built with","Использовано"},{"PC port by Darhkfox","Версия для ПК: Darhkfox"},
    {"Find me over at","Найти меня"},{"Yes","Да"},{"No","Нет"},{"On","Вкл."},{"Off","Выкл."},
    {"Empty","Пусто"},{"Loading","Загрузка"},{"Starting","Запуск"},{"unbound","Не назначено"},
    {"Play","Играть"},{"Load","Загрузить"},{"Back","Назад"},{"Select","Выбрать"},{"Choose","Выбрать"},
    {"Start","Старт"},{"Super Mario Bros. 2","Супер Марио Брос. 2"},{"Super Mario Bros. 3","Супер Марио Брос. 3"},
    {"Super Mario Bros.","Супер Марио Брос."},{"The Lost Levels","Потерянные уровни"},
    {"Four Super Mario classics on one cartridge","Четыре классические игры Марио в одном сборнике"},
    {"Starring Mario & Luigi","В главных ролях: Марио и Луиджи"},
    {"Starring Mario, Luigi, Toad & Peach","Марио, Луиджи, Тоад и Пич"},{"For Super Players","Для опытных игроков"}
  };
  for (const Pair& p : exact) {
    if (text == p.en) { text = p.ru; break; }
  }

  static const Pair fragments[] = {
    {"Slot ","Слот "},{"State ","Состояние "},{"Player ","Игрок "},{"World ","Мир "},
    {" is empty"," пуст"},{" is not compatible"," несовместимо"},{" saved"," сохранено"},
    {" loaded"," загружено"},{" unlocked"," открыто"},{" of "," из "},
    {"On:","Вкл.:"},{"Off:","Выкл.:"},{" (achievements on)"," (достижения включены)"},
    {"Press ","Нажмите "},{"Hold ","Удерживайте "},{"Choose ","Выберите "},
    {"Return to the game.","Вернуться в игру."},{"Game Covers","Обложки игр"},
    {"Fast forward and rewind are off while achievements are on","Ускорение и перемотка отключены, пока включены достижения"},
    {"ROM not found","ROM не найден"},{"Screenshot saved","Снимок экрана сохранён"},
    {"Screenshot failed","Не удалось сделать снимок экрана"},{"Controls reset","Управление сброшено"},
    {"Checking for updates...","Проверка обновлений..."},{"Opened the version ","Открыта страница версии "},
    {" to the launcher"," в главное меню"}
  };
  for (const Pair& p : fragments) {
    size_t at = 0;
    while ((at = text.find(p.en, at)) != std::string::npos) {
      text.replace(at, std::strlen(p.en), p.ru);
      at += std::strlen(p.ru);
    }
  }
  return text;
}
