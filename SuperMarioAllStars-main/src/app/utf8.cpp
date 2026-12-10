#include "app/canvas.h"
#include <unordered_map>
#include <utility>

namespace {
const std::unordered_map<std::string, std::string>& ruUi() {
  static const std::unordered_map<std::string, std::string> table = {
    {"Yes","Да"},
    {"No","Нет"},
    {"Options","Настройки"},
    {"Achievements","Достижения"},
    {"Music Player","Музыкальный проигрыватель"},
    {"Credits","Авторы"},
    {"Quit","Выход"},
    {"Starring Mario & Luigi","В главных ролях Марио и Луиджи"},
    {"Starring Mario, Luigi, Toad & Peach","В главных ролях Марио, Луиджи, Тоад и Пич"},
    {"For Super Players","Для настоящих мастеров"},
    {"Four Super Mario classics on one cartridge","Четыре классические игры Super Mario на одном картридже"},
    {"ROM not found","ROM не найден"},
    {"ROM not found - see the game cards","ROM не найден — см. карточки игр"},
    {"Super Mario All-Stars ROM found","Найден ROM Super Mario All-Stars"},
    {"New Game","Новая игра"},
    {"Press Back for the menu","Нажмите Back, чтобы открыть меню"},
    {"Hold Back for the menu","Удерживайте Back, чтобы открыть меню"},
    {"Press Select or Esc for the menu","Нажмите Select или Esc, чтобы открыть меню"},
    {"Hold Select or press Esc for the menu","Удерживайте Select или нажмите Esc, чтобы открыть меню"},
    {"Quit?","Выйти?"},
    {"Paused","Пауза"},
    {"Resume","Продолжить"},
    {"Return to the game.","Вернуться к игре."},
    {"Press Select In Game","Нажатие Select в игре"},
    {"Save states","Быстрые сохранения"},
    {"Save State","Сохранить состояние"},
    {"Load State","Загрузить состояние"},
    {"Game","Игра"},
    {"Off (achievements on)","Выкл. (достижения включены)"},
    {"Level Select","Выбор уровня"},
    {"Cheats","Читы"},
    {"Sound Select","Выбор звука"},
    {"System","Система"},
    {"Take Screenshot","Снимок экрана"},
    {"Reset Game","Перезапустить игру"},
    {"Reset the game?","Перезапустить игру?"},
    {"Return to Launcher","Вернуться в главное меню"},
    {"Return to the launcher?","Вернуться в главное меню?"},
    {"Quit to Desktop","Выйти"},
    {"Quit to desktop?","Выйти из игры?"},
    {"Save your settings and exit.","Сохранить настройки и выйти."},
    {"Display","Экран"},
    {"Graphics","Графика"},
    {"Colour","Цвет"},
    {"Audio","Звук"},
    {"Controls","Управление"},
    {"Menu Style","Стиль меню"},
    {"Storybook","Книжный"},
    {"Retro","Ретро"},
    {"Themed Dark","Тёмный"},
    {"Classic","Классический"},
    {"Launcher","Главное меню"},
    {"Launcher Shows","Что показывать в главном меню"},
    {"The Four Games","Четыре игры"},
    {"Game Covers","Обложки игр"},
    {"Cover Shape","Форма обложки"},
    {"Fill the Frame","Заполнить рамку"},
    {"Whole Cover","Вся обложка"},
    {"Custom Background","Свой фон"},
    {"Choose Background","Выбрать фон"},
    {"Create Covers Folder","Создать папку обложек"},
    {"Open Covers Folder","Открыть папку обложек"},
    {"Updates","Обновления"},
    {"Check for Updates","Проверить обновления"},
    {"Get Version","Загрузить версию"},
    {"Check Now","Проверить сейчас"},
    {"Checking...","Проверка..."},
    {"Checking for updates...","Проверка обновлений..."},
    {"Update available: v","Доступно обновление: v"},
    {"You have the latest version (","У вас установлена последняя версия ("},
    {"Gameplay","Игровой процесс"},
    {"NES Brick Bounce","Отскок от кирпичей как в NES"},
    {"Multiplayer","Многопользовательская игра"},
    {"Two-Player Co-op","Кооператив на двоих"},
    {"Speed","Скорость"},
    {"Fast Forward","Ускорение"},
    {"Rewind","Перемотка назад"},
    {"Hotkeys","Быстрые кнопки"},
    {"Display Mode","Режим отображения"},
    {"Windowed","В окне"},
    {"Borderless Fullscreen","Полноэкранный без рамки"},
    {"Exclusive Fullscreen","Полноэкранный эксклюзивный"},
    {"Primary","Основной"},
    {"Monitor","Монитор"},
    {"Window Size","Размер окна"},
    {"Aspect Ratio","Соотношение сторон"},
    {"4:3 (Original)","4:3 (оригинал)"},
    {"16:10 Widescreen","16:10 (широкий экран)"},
    {"16:9 Widescreen","16:9 (широкий экран)"},
    {"21:9 Ultrawide","21:9 (ультраширокий экран)"},
    {"Auto (Fill Display)","Авто (по размеру экрана)"},
    {"Pixel Shape","Форма пикселя"},
    {"CRT (8:7, as on a TV)","ЭЛТ (8:7, как на телевизоре)"},
    {"Square (1:1)","Квадрат (1:1)"},
    {"Scaling","Масштабирование"},
    {"Fit","По размеру"},
    {"Integer (Pixel Perfect)","Целочисленный (пиксель в пиксель)"},
    {"Stretch","Растянуть"},
    {"Re-anchor HUD","Переместить HUD к краям"},
    {"Dim Wrap-Around Sides","Затемнять боковые области"},
    {"Widescreen Enemies","Враги на широком экране"},
    {"Original Timing","Оригинальное поведение"},
    {"Active In Full View","Активны во всей видимой области"},
    {"Side Borders","Боковые поля"},
    {"Black","Чёрный"},
    {"Blurred Game","Размытая игра"},
    {"Dark Frame","Тёмная рамка"},
    {"VSync","Вертикальная синхронизация"},
    {"On","Вкл."},
    {"Off","Выкл."},
    {"Black Frame Insertion","Вставка чёрного кадра"},
    {"High Frame Rate","Высокая частота кадров"},
    {"Show FPS","Показывать FPS"},
    {"Filter","Фильтр"},
    {"Nearest (Sharp Pixels)","Ближайший (чёткие пиксели)"},
    {"Sharp Bilinear","Чёткая билинейная фильтрация"},
    {"Smooth (Bilinear)","Сглаживание (билинейная)"},
    {"CRT Scanlines","Строки ЭЛТ"},
    {"CRT Aperture Grille","Апертурная решётка ЭЛТ"},
    {"LCD Grid","Сетка LCD"},
    {"Slang Shader","Шейдер Slang"},
    {"Scanline / Effect Strength","Сила эффекта / строк"},
    {"Screen Curvature","Кривизна экрана"},
    {"Remove Sprite Limit","Снять ограничение спрайтов"},
    {"Colour Profile","Цветовой профиль"},
    {"Original","Оригинал"},
    {"Vivid","Яркий"},
    {"CRT Television","Телевизор с ЭЛТ"},
    {"Muted","Приглушённый"},
    {"Greyscale","Оттенки серого"},
    {"Sepia","Сепия"},
    {"Pocket (Green)","Портативная консоль (зелёный)"},
    {"Virtual (Red)","Виртуальная консоль (красный)"},
    {"Night (Warm)","Ночной (тёплый)"},
    {"Console Accurate","Точная передача цветов консоли"},
    {"Mario's Colours","Цвета Марио"},
    {"Classic NES","Классические цвета NES"},
    {"Fire","Огненный"},
    {"Ice","Ледяной"},
    {"Shadow","Теневой"},
    {"Gold","Золотой"},
    {"Forest","Лесной"},
    {"Ocean","Океанический"},
    {"Luigi's Colours","Цвета Луиджи"},
    {"Brightness","Яркость"},
    {"Contrast","Контрастность"},
    {"Saturation","Насыщенность"},
    {"Gamma","Гамма"},
    {"Colour Temperature","Цветовая температура"},
    {"Colour Vision Assist","Коррекция цветовосприятия"},
    {"Protanopia","Протанопия"},
    {"Deuteranopia","Дейтеранопия"},
    {"Tritanopia","Тританопия"},
    {"Reset Picture Settings","Сбросить настройки изображения"},
    {"Volume","Громкость"},
    {"Music Volume","Громкость музыки"},
    {"Sound Effects Volume","Громкость эффектов"},
    {"Latency","Задержка"},
    {"Mute When Unfocused","Отключать звук в фоне"},
    {"Custom Soundtrack (MSU-1)","Свой саундтрек (MSU-1)"},
    {"Music Pack","Музыкальный набор"},
    {"Restart With This Pack","Перезапустить с этим набором"},
    {"Restart the game with this music?","Перезапустить игру с этой музыкой?"},
    {"Music Pack Volume","Громкость музыкального набора"},
    {"Create MSU-1 Folder","Создать папку MSU-1"},
    {"Open MSU-1 Folder","Открыть папку MSU-1"},
    {"Player 1 Keyboard","Клавиатура игрока 1"},
    {"Player 1 Joypad","Геймпад игрока 1"},
    {"Player 2 Keyboard","Клавиатура игрока 2"},
    {"Player 2 Joypad","Геймпад игрока 2"},
    {"Player 1 Uses","Игрок 1 использует"},
    {"Player 2 Uses","Игрок 2 использует"},
    {"Select Button","Кнопка Select"},
    {"Opens Menu","Открывает меню"},
    {"Tap: Game Select  -  Hold: Menu","Нажатие: выбор игры — удержание: меню"},
    {"Menu Buttons","Кнопки меню"},
    {"Bottom Confirms","Нижняя кнопка — подтвердить"},
    {"Right Confirms","Правая кнопка — подтвердить"},
    {"Stick Deadzone","Мёртвая зона стика"},
    {"Touch screen","Сенсорный экран"},
    {"On-Screen Controls","Экранные кнопки"},
    {"While Touching","При касании"},
    {"Always","Всегда"},
    {"Never","Никогда"},
    {"Controls Opacity","Прозрачность кнопок"},
    {"Restore Default Controls","Восстановить управление по умолчанию"},
    {"Controls reset","Настройки управления сброшены."},
    {"No cheats available.","Читы недоступны."},
    {"Disable All Cheats","Отключить все читы"},
    {"Level select is not available.","Выбор уровня недоступен."},
    {"Character","Персонаж"},
    {"Players","Игроки"},
    {"Co-op","Кооператив"},
    {"Empty","Пусто"},
    {"Loading","Загрузка"},
    {"Loading...","Загрузка..."},
    {"All-Stars Title","Заставка All-Stars"},
    {"Game Select","Выбор игры"},
    {"Super Mario Bros. Title","Заставка Super Mario Bros."},
    {"The Lost Levels Title","Заставка The Lost Levels"},
    {"Overworld","Поверхность"},
    {"Underground","Подземелье"},
    {"Underwater","Под водой"},
    {"Castle","Замок"},
    {"Coin Heaven","Небо монет"},
    {"Starman","Звезда"},
    {"Pipe Intro","Вход в трубу"},
    {"Course Clear","Уровень пройден"},
    {"World Clear","Мир пройден"},
    {"Castle Clear (Toad)","Замок пройден (Тоад)"},
    {"Castle Clear (Princess)","Замок пройден (принцесса)"},
    {"Lose a Life","Потеря жизни"},
    {"Game Over","Конец игры"},
    {"Ending (Super Mario Bros.)","Концовка (Super Mario Bros.)"},
    {"Ending (The Lost Levels)","Концовка (The Lost Levels)"},
    {"Ending (Full Length)","Полная концовка"},
    {"Title Theme","Тема заставки"},
    {"Character Select","Выбор персонажа"},
    {"Subspace","Подпространство"},
    {"Boss","Босс"},
    {"Wart","Ворт"},
    {"Item Get / 1-Up","Получение предмета / 1-UP"},
    {"Boss Defeated","Босс побеждён"},
    {"Level Clear","Уровень пройден"},
    {"Warp","Телепортация"},
    {"Short Fanfare","Короткая фанфара"},
    {"Ending","Концовка"},
    {"Title","Заставка"},
    {"Battle Game","Боевая игра"},
    {"Athletic","Спортивный уровень"},
    {"Fortress","Крепость"},
    {"Airship","Дирижабль"},
    {"King's Throne Room","Тронный зал короля"},
    {"Hammer Bros. Battle","Бой с братьями-черепахами"},
    {"Koopaling Battle","Бой с Купалингом"},
    {"Final Battle","Финальная битва"},
    {"P-Switch","P-переключатель"},
    {"Victory","Победа"},
    {"Royal Fanfare","Королевская фанфара"},
    {"Flute Fanfare","Фанфара флейты"},
    {"World 1: Grass Land","Мир 1: Травяная страна"},
    {"World 2: Desert Land","Мир 2: Пустынная страна"},
    {"World 3: Water Land","Мир 3: Водная страна"},
    {"World 4: Giant Land","Мир 4: Страна великанов"},
    {"World 5: Sky Land","Мир 5: Небесная страна"},
    {"World 6: Ice Land","Мир 6: Ледяная страна"},
    {"World 7: Pipe Land","Мир 7: Страна труб"},
    {"World 8: Dark Land","Мир 8: Тёмная страна"},
    {"Warp Zone","Зона телепортации"},
    {"Toad House","Дом Тоада"},
    {"Spade Bonus Game","Бонусная игра «Пики»"},
    {"Music Box","Музыкальная шкатулка"},
    {"All-Stars Menu","Меню All-Stars"},
    {"Nothing playing","Ничего не воспроизводится"},
    {"Collection","Коллекция"},
    {"After a Track","После окончания трека"},
    {"Stop","Остановить"},
    {"Repeat","Повторять"},
    {"Play Next","Следующий трек"},
    {"Tracks","Дорожки"},
    {"Loops","Зацикливается"},
    {"Plays once","Воспроизводится один раз"},
    {"Sound Bank","Звуковой банк"},
    {"Sound Effect A","Звуковой эффект A"},
    {"Sound Effect B","Звуковой эффект B"},
    {"Sound Effect C","Звуковой эффект C"},
    {"Enter","Enter"},
    {"Space","Пробел"},
    {"Left","Влево"},
    {"Right","Вправо"},
    {"Up","Вверх"},
    {"Down","Вниз"},
    {"Start","Старт"},
    {"Select","Выбор"},
    {"Fullscreen","Полный экран"},
    {"Screenshot","Снимок экрана"},
    {"View/Select","Просмотр / Выбор"},
    {"Menu/Start","Меню / Старт"},
    {"L-Stick Press","Нажатие левого стика"},
    {"R-Stick Press","Нажатие правого стика"},
    {"D-Pad Up","Крестовина вверх"},
    {"D-Pad Down","Крестовина вниз"},
    {"D-Pad Left","Крестовина влево"},
    {"D-Pad Right","Крестовина вправо"},
    {"Export to CSV","Экспорт в CSV"},
    {"Export failed: ","Не удалось экспортировать: "},
    {"Screenshot saved","Снимок экрана сохранён"},
    {"Screenshot failed","Не удалось сделать снимок экрана"},
    {"Saving game progress failed","Не удалось сохранить игровой прогресс"},
    {"Could not save game progress (is the disk full?)","Не удалось сохранить игровой прогресс (диск заполнен?)"},
    {"Open Patreon in your browser","Открыта страница Patreon в браузере"},
    {"Visit it on a phone or a computer.","Откройте ссылку на телефоне или компьютере."}
  };
  return table;
}
std::string translateUi(const std::string& source) {
  const auto it = ruUi().find(source);
  if (it != ruUi().end()) return it->second;
  static const std::pair<const char*, const char*> prefixes[] = {
    {"Choose Cover: ", "Выбрать обложку: "}, {"Get Version ", "Загрузить версию "},
    {"Version ", "Версия "}, {"Update available: v", "Доступно обновление: v"},
    {"Slot ", "Слот "}, {"State ", "Слот "}, {"File ", "Файл "}, {"Track ", "Трек "},
    {"Player ", "Игрок "}, {"World ", "Мир "}, {"Pad ", "Геймпад "},
    {"Progress ", "Прогресс "}, {"Press a button for ", "Нажмите кнопку для "},
    {"Opened the version ", "Открыта страница версии "}, {"Opened ", "Открыта страница "},
    {"Not used: ", "Не используется: "}, {"Playing ", "Воспроизводится "},
    {"Erase File ", "Удалить файл "}, {"Hold ", "Удерживайте "}, {"Start ", "Запустить "}
  };
  for (const auto& p : prefixes) {
    const std::string prefix(p.first);
    if (source.compare(0, prefix.size(), prefix) == 0)
      return std::string(p.second) + source.substr(prefix.size());
  }
  return source;
}
}  // namespace

std::wstring widenUtf8(const std::string& s) {
  const std::string translated = translateUi(s);
  std::wstring w;
  w.reserve(translated.size());
  for (size_t i = 0; i < translated.size();) {
    uint8_t c = (uint8_t)translated[i];
    uint32_t cp;
    int n;
    if (c < 0x80) cp = c, n = 1;
    else if ((c & 0xe0) == 0xc0) cp = c & 0x1f, n = 2;
    else if ((c & 0xf0) == 0xe0) cp = c & 0x0f, n = 3;
    else if ((c & 0xf8) == 0xf0) cp = c & 0x07, n = 4;
    else cp = 0xfffd, n = 1;
    if (i + n > translated.size()) {
      cp = 0xfffd;
      n = (int)(translated.size() - i);
    } else {
      for (int k = 1; k < n; k++) cp = cp << 6 | ((uint8_t)translated[i + k] & 0x3f);
    }
    i += n;
    if (sizeof(wchar_t) == 2 && cp >= 0x10000) {
      cp -= 0x10000;
      w += (wchar_t)(0xd800 + (cp >> 10));
      w += (wchar_t)(0xdc00 + (cp & 0x3ff));
    } else {
      w += (wchar_t)cp;
    }
  }
  return w;
}

std::string narrowUtf8(const std::wstring& w) {
  std::string s;
  s.reserve(w.size());
  for (size_t i = 0; i < w.size(); i++) {
    uint32_t cp = (uint32_t)w[i];
    if (sizeof(wchar_t) == 2 && cp >= 0xd800 && cp < 0xdc00 && i + 1 < w.size()) {
      uint32_t lo = (uint32_t)w[i + 1];
      if (lo >= 0xdc00 && lo < 0xe000) {
        cp = 0x10000 + ((cp - 0xd800) << 10) + (lo - 0xdc00);
        i++;
      }
    }
    if (cp < 0x80) {
      s += (char)cp;
    } else if (cp < 0x800) {
      s += (char)(0xc0 | cp >> 6);
      s += (char)(0x80 | (cp & 0x3f));
    } else if (cp < 0x10000) {
      s += (char)(0xe0 | cp >> 12);
      s += (char)(0x80 | ((cp >> 6) & 0x3f));
      s += (char)(0x80 | (cp & 0x3f));
    } else {
      s += (char)(0xf0 | cp >> 18);
      s += (char)(0x80 | ((cp >> 12) & 0x3f));
      s += (char)(0x80 | ((cp >> 6) & 0x3f));
      s += (char)(0x80 | (cp & 0x3f));
    }
  }
  return s;
}
