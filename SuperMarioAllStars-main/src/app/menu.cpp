#include "menu.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <utility>

#ifdef SMAS_LANGUAGE_RU
namespace { std::string translateUiRu(const std::string& value); }
#endif

MenuItem MenuItem::action(std::string l, std::function<void()> f, std::string h) {
  MenuItem m;
  m.kind = Action;
  m.label = std::move(l);
  m.onActivate = std::move(f);
  m.help = std::move(h);
  return m;
}
MenuItem MenuItem::submenu(std::string l, std::function<void()> f, std::string h) {
  MenuItem m = action(std::move(l), std::move(f), std::move(h));
  m.kind = Submenu;
  return m;
}
MenuItem MenuItem::toggle(std::string l, std::function<int()> g, std::function<void(int)> s, std::string h) {
  MenuItem m;
  m.kind = Toggle;
  m.label = std::move(l);
  m.get = std::move(g);
  m.set = std::move(s);
  m.help = std::move(h);
  return m;
}
MenuItem MenuItem::choice(std::string l, std::vector<std::string> opts, std::function<int()> g,
                          std::function<void(int)> s, std::string h) {
  MenuItem m;
  m.kind = Choice;
  m.label = std::move(l);
  auto o = std::make_shared<std::vector<std::string>>(std::move(opts));
  m.options = [o]() { return *o; };
  m.get = std::move(g);
  m.set = std::move(s);
  m.help = std::move(h);
  return m;
}
MenuItem MenuItem::slider(std::string l, int mn, int mx, int st, std::function<int()> g, std::function<void(int)> s,
                          std::string suffix, std::string h) {
  MenuItem m;
  m.kind = Slider;
  m.label = std::move(l);
  m.minV = mn;
  m.maxV = mx;
  m.step = st;
  m.get = std::move(g);
  m.set = std::move(s);
  m.suffix = std::move(suffix);
  m.help = std::move(h);
  m.wrap = false;
  return m;
}
MenuItem MenuItem::info(std::string l, std::string h) {
  MenuItem m;
  m.kind = Label;
  m.label = std::move(l);
  m.help = std::move(h);
  return m;
}
MenuItem MenuItem::separator(std::string l) {
  MenuItem m;
  m.kind = Separator;
  m.label = std::move(l);
  return m;
}

std::wstring Menu::widen(const std::string& s) {
#ifdef SMAS_LANGUAGE_RU
  return widenUtf8(translateUiRu(s));
#else
  return widenUtf8(s);
#endif
}

namespace {

#ifdef SMAS_LANGUAGE_RU
std::string translateUiRu(const std::string& value) {
  static const std::pair<const char*, const char*> kRu[] = {
    {" is available"," доступно"},
    {" is empty"," пуст"},
    {" is not compatible"," несовместимо"},
    {" loads in game)."," — загрузить в игре)."},
    {" of "," из "},
    {" saves, "," — сохранить, "},
    {" to run the game at 4x speed (sound off)."," для игры на скорости 4× (без звука)."},
    {" to step back through the last minute of play. Saved game progress is never undone."," для перемотки последней минуты игры. Сохранённый игровой прогресс не отменяется."},
    {" unlocked"," открыто"},
    {"\"roms\" folder beside the game.","\"roms\" рядом с игрой."},
    {"(.sfc or .smc, 2048 KB).","(.sfc или .smc, 2048 КБ)."},
    {"(dark, under the game's own heading) or Classic (the original dark panel).","(тёмная тема под игровым заголовком) или Классический (исходная тёмная панель)."},
    {"1 Player","1 игрок"},
    {"1-2 Players","1–2 игрока"},
    {"16:10 Widescreen","Широкий экран 16:10"},
    {"16:9 Widescreen","Широкий экран 16:9"},
    {"21:9 Ultrawide","Сверхширокий 21:9"},
    {"4:3 (Original)","4:3 (оригинал)"},
    {"A covers folder is ready beside the .xex - copy your pictures there over FTP","Папка covers создана рядом с .xex — скопируйте туда изображения по FTP."},
    {"A pack is a folder in the msu folder: its MSU-1 patch (.bps or .ips) and tracks (.pcm).","Набор — это папка внутри msu с патчем MSU-1 (.bps или .ips) и звуковыми дорожками (.pcm)."},
    {"A picture from your phone for the launcher (turn Custom Background on).","Изображение для главного экрана (включите «Свой фон»)."},
    {"A picture from your phone for this card (turn Game Covers on to see it).","Изображение для этой карточки (включите «Обложки игр», чтобы увидеть его)."},
    {"Achievements","Достижения"},
    {"Achievements count from your next Reset Game","Учёт достижений начнётся после перезапуска игры"},
    {"Across the collection","Во всех играх сборника"},
    {"Active In Full View","Активны в полной области"},
    {"Active: enemies spawn at the edge of the wide view and behave normally there. Original: identical to the 4:3 game.","«Активны»: враги появляются у края широкой области и ведут себя там обычно. «Оригинальный тайминг»: поведение такое же, как в режиме 4:3."},
    {"After a Track","После композиции"},
    {"Airship","Дирижабль"},
    {"All the King's Wands","Все королевские жезлы"},
    {"All-Star","Звезда сборника"},
    {"All-Stars Menu","Меню All-Stars"},
    {"All-Stars Title","Заставка All-Stars"},
    {"Already playing","Уже воспроизводится"},
    {"Always","Всегда"},
    {"Always Fire Mario","Всегда Огненный Марио"},
    {"Always Raccoon","Всегда Енот"},
    {"Android Edition","Издание для Android"},
    {"Any character can hover by holding the jump button.","Любой персонаж может парить при удержании кнопки прыжка."},
    {"Apr","Апр"},
    {"Aspect Ratio","Соотношение сторон"},
    {"Athletic","Спортивный уровень"},
    {"Audio","Звук"},
    {"Aug","Авг"},
    {"Auto (Fill Display)","Авто (по размеру экрана)"},
    {"Back","Назад"},
    {"Back to its save files. Progress is kept only if the game saved it.","Вернуться к файлам сохранения. Прогресс сохраняется, только если игра успела его записать."},
    {"Barbecue Bowser","Поджарить Боузера"},
    {"Battle Game","Боевая игра"},
    {"Black","Чёрные"},
    {"Black Frame Insertion","Вставка чёрных кадров"},
    {"Blow a warp whistle to reach the Warp Zone.","Сыграйте на волшебной флейте, чтобы попасть в зону переходов."},
    {"Blurred Game","Размытая игра"},
    {"Bomb Squad","Бомбардировщики"},
    {"Borderless Fullscreen","Полный экран без рамки"},
    {"Boss","Босс"},
    {"Boss Defeated","Босс побеждён"},
    {"Bottom Confirms","Подтверждение нижней кнопкой"},
    {"Bowser Flambé","Боузер фламбе"},
    {"Brightness","Яркость"},
    {"Bro Down","Победить Брата"},
    {"Brother Beater","Укротитель братьев"},
    {"Browse and listen to the soundtrack of all four games.","Прослушивание музыкальных тем всех четырёх игр."},
    {"Built with","Использованные технологии"},
    {"CRT (8:7, as on a TV)","ЭЛТ (8:7, как на ТВ)"},
    {"CRT Aperture Grille","ЭЛТ: апертурная решётка"},
    {"CRT Scanlines","ЭЛТ: строки развёртки"},
    {"CRT Television","ЭЛТ-телевизор"},
    {"CRT matches how the game looked on a television.","ЭЛТ соответствует тому, как игра выглядела на телевизоре."},
    {"Castle","Замок"},
    {"Castle Clear (Princess)","Замок пройден (принцесса)"},
    {"Castle Clear (Toad)","Замок пройден (Тоад)"},
    {"Castle Crasher","Покоритель замков"},
    {"Cat and Mouser","Кот и мышелов"},
    {"Celebration","Праздник"},
    {"Character","Персонаж"},
    {"Character Select","Выбор персонажа"},
    {"Cheats","Читы"},
    {"Cheats, Level Select, Fast Forward and Rewind are switched off.","Читы, выбор уровня, ускорение и перемотка отключены."},
    {"Cheats, Level Select, Fast Forward and Rewind come back. Achievements count again after Reset Game.","Читы, выбор уровня, ускорение и перемотка снова станут доступны. Достижения снова будут учитываться после перезапуска игры."},
    {"Check Now","Проверить сейчас"},
    {"Check for Updates","Проверять обновления"},
    {"Checking for updates...","Проверка обновлений..."},
    {"Checking...","Проверка..."},
    {"Choose Background","Выбрать фон"},
    {"Choose Cover: ","Выбрать обложку: "},
    {"Choose Restart With This Pack below to hear it now (or it starts with your next game). ","Чтобы включить сейчас, выберите «Перезапустить с этим набором» (иначе музыка включится при следующем запуске игры). "},
    {"Choose each picture below (PNG or JPG).","Выберите ниже каждое изображение (PNG или JPG)."},
    {"Choose the save-state slot (","Выберите слот сохранения ("},
    {"Choose which display the game appears on.","Выберите экран, на котором будет отображаться игра."},
    {"Classic","Классический"},
    {"Classic NES","Классическая NES"},
    {"Classic sound test","Классический тест звука"},
    {"Classic sound test: play any music number and sound effect.","Классический тест звука: воспроизведение любой музыкальной темы или звукового эффекта."},
    {"Clear a castle in the LUIGI GAME.","Пройдите замок в режиме Луиджи."},
    {"Clear a castle without getting hurt.","Пройдите замок, не получив урона."},
    {"Clear a level with each of the four heroes.","Пройдите уровень каждым из четырёх героев."},
    {"Clear a level without getting hurt.","Пройдите уровень, не получив урона."},
    {"Clear the castle of World 1.","Пройдите замок первого мира."},
    {"Clear the castle of World D.","Пройдите замок мира D."},
    {"Clear the castle of every world.","Пройдите замки всех миров."},
    {"Clear the castles of Worlds 1 to 8.","Пройдите замки миров с 1-го по 8-й."},
    {"Click here to choose your ROM, or put","Нажмите здесь, чтобы выбрать ROM, или поместите"},
    {"Climb a vine up to a hidden area.","Поднимитесь по лиане в скрытую область."},
    {"Cloud Nine","На седьмом небе"},
    {"Co-op","Вдвоём"},
    {"Coin Heaven","Небесные монеты"},
    {"Coin Hoard","Монетное сокровище"},
    {"Coin Purse","Кошелёк монет"},
    {"Collect 100 coins for an extra life.","Соберите 100 монет и получите дополнительную жизнь."},
    {"Collect five cherries and catch the Starman.","Соберите пять вишен и поймайте звезду."},
    {"Collect three Star cards at the goal.","Соберите три карточки со звёздами у финиша."},
    {"Collect three matching cards at the goal.","Соберите три одинаковые карточки у финиша."},
    {"Collection","Сборник"},
    {"Colour","Цвет"},
    {"Colour Temperature","Цветовая температура"},
    {"Colour Vision Assist","Коррекция цветовосприятия"},
    {"Colour profiles, picture adjustments and accessibility filters.","Цветовые профили, коррекция изображения и фильтры доступности."},
    {"Completionist","Идеальное прохождение"},
    {"Console Accurate","Точный для консоли"},
    {"Contrast","Контрастность"},
    {"Controls","Управление"},
    {"Controls Opacity","Прозрачность кнопок"},
    {"Controls reset","Управление сброшено"},
    {"Cool Customer","Хладнокровие"},
    {"Could not save game progress","Не удалось сохранить игровой прогресс"},
    {"Could not save game progress (is the disk full?)","Не удалось сохранить прогресс игры (диск заполнен?)"},
    {"Could not save state","Не удалось сохранить состояние"},
    {"Could not save state ","Не удалось сохранить состояние "},
    {"Couldn't reach GitHub to check for updates","Не удалось подключиться к GitHub для проверки обновлений"},
    {"Course Clear","Уровень пройден"},
    {"Cover Shape","Форма обложки"},
    {"Create Covers Folder","Создать папку обложек"},
    {"Create MSU-1 Folder","Создать папку MSU-1"},
    {"Credits","Авторы"},
    {"Custom Background","Свой фон"},
    {"Custom Soundtrack (MSU-1)","Своя музыка (MSU-1)"},
    {"Dark Frame","Тёмная рамка"},
    {"Dark Land","Тёмная страна"},
    {"Dec","Дек"},
    {"Defeat 100 enemies.","Победите 100 врагов."},
    {"Defeat 5 enemies with one Starman.","Победите пять врагов с помощью одной звезды."},
    {"Defeat Birdo.","Победите Бирдо."},
    {"Defeat Bowser and rescue the Princess.","Победите Боузера и спасите принцессу."},
    {"Defeat Bowser with fireballs instead of the axe.","Победите Боузера огненными шарами, а не топором."},
    {"Defeat Clawgrip in World 5.","Победите Клоугрипа в мире 5."},
    {"Defeat Fryguy in World 4.","Победите Фрайгая в мире 4."},
    {"Defeat Mouser again in World 3.","Снова победите Маузера в мире 3."},
    {"Defeat Mouser in World 1.","Победите Маузера в мире 1."},
    {"Defeat Tryclyde again in World 6.","Снова победите Трайклайда в мире 6."},
    {"Defeat Tryclyde in World 2.","Победите Трайклайда в мире 2."},
    {"Defeat Wart and free Subcon.","Победите Варта и освободите Субкон."},
    {"Defeat a Hammer Bro.","Победите Брата-молотобойца."},
    {"Defeat a Koopaling and return a king's wand.","Победите Купалинга и верните королевский жезл."},
    {"Defeat the false Bowser at the end of World 1.","Победите самозванца Боузера в конце первого мира."},
    {"Defeat three enemies at once.","Победите трёх врагов одновременно."},
    {"Deuteranopia","Дейтеранопия"},
    {"Dim Wrap-Around Sides","Затемнять края экрана"},
    {"Disable All Cheats","Отключить все читы"},
    {"Display","Экран"},
    {"Display, graphics, colour, audio, controls, speed and achievements.","Экран, графика, цвет, звук, управление, скорость и достижения."},
    {"Down the Jar","Вниз по банке"},
    {"Dream Team","Команда мечты"},
    {"Each one pops up as you earn it; the menu's Achievements page lists them all.","Уведомления появляются при получении; полный список находится в разделе «Достижения»."},
    {"Effects on channel A (Enter plays).","Эффекты канала A (Enter — воспроизвести)."},
    {"Effects on channel C (Enter plays).","Эффекты канала C (Enter — воспроизвести)."},
    {"Egg Return","Яичный ответ"},
    {"Empty","Пусто"},
    {"Empty item slots on the world map are refilled with power-ups.","Пустые ячейки предметов на карте мира заполняются усилениями."},
    {"Ending (Full Length)","Полная финальная тема"},
    {"Ending (Super Mario Bros.)","Финал (Super Mario Bros.)"},
    {"Ending (The Lost Levels)","Финал (The Lost Levels)"},
    {"Enemies cannot hurt you, without the star's music or touch (pits and lava still can).","Враги не могут причинить вам вреда, как и звёздная музыка; ямы и лава по-прежнему опасны."},
    {"Enter Subspace.","Попадите в Подпространство."},
    {"Enter every level with at least the raccoon suit.","Начинайте каждый уровень как минимум в костюме енота."},
    {"Every character jumps as high as a charged jump.","Все персонажи прыгают на высоту заряженного прыжка."},
    {"Every game's achievements, and what you have earned.","Достижения каждой игры и уже полученные награды."},
    {"Exclusive Fullscreen","Эксклюзивный полный экран"},
    {"Export to CSV","Экспортировать в CSV"},
    {"Express to World 8","Экспресс в мир 8"},
    {"Extra Lives","Запас жизней"},
    {"F11 toggles windowed mode.","F11 переключает оконный режим."},
    {"Fast Forward","Ускорение"},
    {"Fast forward (hold)","Ускорение (удерживать)"},
    {"Fast forward and rewind are off while achievements are on (Options > Achievements)","Ускорение и перемотка отключены при включённых достижениях (Настройки > Достижения)"},
    {"Feb","Фев"},
    {"File ","Файл "},
    {"Fill all 28 item slots.","Заполните все 28 ячеек инвентаря."},
    {"Fill the Frame","Заполнить область"},
    {"Fill the Frame: the cover fills its card's square frame, its edges trimmed (a tall box's mostly from the bottom). Whole Cover: all of it, with dark bars beside a tall one.","«Заполнить область»: обложка заполняет квадрат карточки, лишние края обрезаются (у вертикальной обложки преимущественно снизу). «Вся обложка»: изображение показывается целиком, а по бокам вертикальной обложки остаются тёмные полосы."},
    {"Filters, CRT effects and sprite options.","Фильтры, эффекты ЭЛТ и параметры спрайтов."},
    {"Final Battle","Последняя битва"},
    {"Find a mushroom in Subspace.","Найдите гриб в Подпространстве."},
    {"Find me over at","Мои страницы"},
    {"Finish World 1-1 with 300 or more on the clock.","Завершите мир 1-1, оставив не менее 300 секунд."},
    {"Finish a level as Luigi.","Завершите уровень за Луиджи."},
    {"Finish a level to a fireworks display.","Завершите уровень фейерверком."},
    {"Finish all four games.","Завершите все четыре игры."},
    {"Finish the game from World 1-1 without using a warp zone.","Пройдите игру с мира 1-1, не пользуясь трубами-переходами."},
    {"Fire","Огонь"},
    {"Fired Up","Огненная мощь"},
    {"Fireworks Show","Фейерверк"},
    {"Fit","По размеру"},
    {"Five-Up","Пять жизней"},
    {"Float Like Peach","Парить как Пич"},
    {"Flute Fanfare","Фанфара флейты"},
    {"Fly with a P-Wing.","Полетайте с помощью крыла P."},
    {"For Super Players","Для опытных игроков"},
    {"Forest","Лес"},
    {"Fortress","Крепость"},
    {"Four Hearts","Четыре сердца"},
    {"Four Super Mario classics on one cartridge","Четыре классические игры о Марио в одном сборнике"},
    {"Frog Prince","Принц-лягушка"},
    {"Full Health","Полное здоровье"},
    {"Full House","Полный набор"},
    {"Full P-Meter","Полная шкала P"},
    {"Full of Heart","Полное сердце"},
    {"Fullscreen","Полный экран"},
    {"Fullscreen, monitor, widescreen and scaling.","Полноэкранный режим, монитор, широкий экран и масштабирование."},
    {"Game","Игра"},
    {"Game Covers","Обложки игр"},
    {"Game Over","Конец игры"},
    {"Game Select","Выбор игры"},
    {"Gameplay","Игровой процесс"},
    {"Gamma","Гамма"},
    {"Get sent back by a warp zone.","Вернитесь назад через трубу-переход."},
    {"Gold","Золото"},
    {"Goomba Stomper","Гумба-топотун"},
    {"Grab a Fire Flower.","Подберите огненный цветок."},
    {"Grab a flagpole at the very top for 5000 points.","Коснитесь верхушки флагштока и получите 5000 очков."},
    {"Graphics","Графика"},
    {"Green Machine","Зелёная машина"},
    {"Greyscale","Оттенки серого"},
    {"Hammer Bros. Battle","Битва с Братьями-молотобойцами"},
    {"Hammer Time","Время молота"},
    {"Have 10 lives at once.","Накопите 10 жизней одновременно."},
    {"Have 20 lives at once.","Накопите 20 жизней одновременно."},
    {"Have 99 lives.","Накопите 99 жизней."},
    {"Have four hearts of health.","Получите четыре сердца здоровья."},
    {"Heads Will Roll","Головы полетят"},
    {"High Frame Rate","Высокая частота кадров"},
    {"Hold ","Удерживайте "},
    {"Hold Back for the menu","Удерживайте Back, чтобы открыть меню"},
    {"Hold Select or press Esc for the menu","Удерживайте Select или нажмите Esc, чтобы открыть меню"},
    {"Hold the jump button to float slowly back down.","Удерживайте прыжок, чтобы медленно опускаться."},
    {"Hop into Kuribo's Shoe.","Запрыгните в башмак Курибо."},
    {"Hot Stuff","Горячо"},
    {"Hotkeys","Быстрые кнопки"},
    {"How these menus look: Storybook (bright and chunky), Retro (black, bricks and a pixel font), Themed Dark ","Внешний вид меню: Книжный (яркий), Ретро (чёрный фон, кирпичи и пиксельный шрифт), Тёмная тема "},
    {"How these menus look: Storybook (bright and chunky), Retro (black, bricks and a pixel font), Themed Dark (dark, under the game's own heading) or Classic (the original dark panel).","Внешний вид меню: «Книжный» (яркий), «Ретро» (чёрный фон, кирпичи и пиксельный шрифт), «Тёмная тема» (тёмный фон под игровым заголовком) или «Классический» (исходная тёмная панель)."},
    {"Ice","Лёд"},
    {"If the Shoe Fits","Башмак по ноге"},
    {"In widescreen, move score, lives and timers out to the screen edges (SMB3's status bar stays centred).","В широком режиме счёт, жизни и таймеры перемещаются к краям экрана (строка состояния SMB3 остаётся по центру)."},
    {"Infinite Flight","Бесконечный полёт"},
    {"Infinite Lives","Бесконечные жизни"},
    {"Infinite Time","Бесконечное время"},
    {"Integer (Pixel Perfect)","Целочисленное (пиксель в пиксель)"},
    {"Integer scaling keeps every pixel the same size (with CRT pixels, as close to 8:7 as whole screen pixels allow).","Целочисленное масштабирование сохраняет одинаковый размер пикселей (для ЭЛТ-пикселей соотношение максимально близко к 8:7 с учётом целых пикселей экрана)."},
    {"Invincibility","Неуязвимость"},
    {"Item Get / 1-Up","Получение предмета / 1-UP"},
    {"Jackpot","Джекпот"},
    {"Jan","Янв"},
    {"Joypad","Геймпад"},
    {"Jul","Июл"},
    {"Jump","Прыжок"},
    {"Jump and skid sounds (Enter plays).","Звуки прыжка и торможения (Enter — воспроизвести)."},
    {"Jump straight to any world and level of the four games.","Перейти сразу к любому миру и уровню одной из четырёх игр."},
    {"Jumps, coins, stomps and the rest. 0% turns them off and keeps the music.","Прыжки, монеты, удары и остальные эффекты. При 0% эффекты отключаются, музыка остаётся."},
    {"Jun","Июн"},
    {"Keep the fire flower power-up at all times.","Огненное усиление сохраняется постоянно."},
    {"Keyboard","Клавиатура"},
    {"Keyboard and joypad bindings for both players.","Назначение клавиш и кнопок геймпадов для обоих игроков."},
    {"King's Throne Room","Тронный зал короля"},
    {"Koopa Krusher","Гроза Купа"},
    {"Koopaling Battle","Битва с Купалингом"},
    {"LCD Grid","Сетка ЖК-дисплея"},
    {"Latency","Задержка звука"},
    {"Launcher","Главный экран"},
    {"Launcher Shows","На главном экране"},
    {"Leave this game for the launcher, to pick another.","Выйти из этой игры в главное меню, чтобы выбрать другую."},
    {"Left/Right choose a number, Enter plays it.","Влево/вправо — выбрать номер, Enter — воспроизвести."},
    {"Level Clear","Уровень пройден"},
    {"Level Select","Выбор уровня"},
    {"Level select couldn't reach the game. Try again from the game select screen.","Не удалось открыть выбранный уровень. Попробуйте снова с экрана выбора игры."},
    {"Level select is not available for this game","Выбор уровня недоступен для этой игры."},
    {"Level select is not available.","Выбор уровня недоступен."},
    {"Lives Galore","Море жизней"},
    {"Lives never drop below 10.","Количество жизней не опускается ниже 10."},
    {"Lives to Spare","Запас жизней"},
    {"Load State","Загрузить состояние"},
    {"Load state","Загрузить состояние"},
    {"Loading","Загрузка"},
    {"Lofty Leap","Высокий прыжок"},
    {"Loops","Повторяется"},
    {"Lose a Life","Потеря жизни"},
    {"Lost Legion","Потерянный легион"},
    {"Lost No More","Больше не потерян"},
    {"Lost but Unharmed","Потерян, но цел"},
    {"Lower values respond faster; raise it if you hear crackling.","Меньшие значения уменьшают задержку; увеличьте её, если слышны треск или прерывания."},
    {"Luigi","Луиджи"},
    {"Lullaby","Колыбельная"},
    {"Makes the covers folder beside the .xex. After adding pictures, switch Game Covers (or Custom Background) off and on again to read them.","Создаёт папку covers рядом с .xex. После добавления изображений выключите и снова включите «Обложки игр» (или «Свой фон»), чтобы загрузить их."},
    {"Mar","Мар"},
    {"Mario","Марио"},
    {"Mario and Luigi play at once, Luigi on controller 2, in Super Mario Bros., The Lost Levels and Super Mario Bros. 3 (the screen follows both; a player left idle a few seconds is brought along). Each of those games' title screens also has CO-OP GAME, which sets this.","Марио и Луиджи играют одновременно; Луиджи управляется вторым геймпадом в Super Mario Bros., The Lost Levels и Super Mario Bros. 3. Камера следует за обоими игроками; если один бездействует несколько секунд, его перемещает к другому. В меню каждой из этих игр также есть пункт CO-OP GAME, который включает этот режим."},
    {"May","Май"},
    {"Menu","Меню"},
    {"Menu Buttons","Кнопки меню"},
    {"Menu Style","Стиль меню"},
    {"Moon Jump","Лунный прыжок"},
    {"Multiplayer","Совместная игра"},
    {"Mushroom Hunter","Охотник за грибами"},
    {"Music","Музыка"},
    {"Music Box","Музыкальная шкатулка"},
    {"Music Pack","Музыкальный набор"},
    {"Music Pack Volume","Громкость музыкального набора"},
    {"Music Player","Музыкальный плеер"},
    {"Music Volume","Громкость музыки"},
    {"Mute When Unfocused","Отключать звук в фоне"},
    {"Muted","Приглушённый"},
    {"NES Brick Bounce","Отскок от блоков NES"},
    {"Nearest (Sharp Pixels)","Ближайший (чёткие пиксели)"},
    {"Negative values are cooler (bluer), positive values warmer.","Отрицательные значения делают изображение холоднее (синее), положительные — теплее."},
    {"Never","Никогда"},
    {"Night (Warm)","Ночной (тёплый)"},
    {"No","Нет"},
    {"No Time to Lose","Ни секунды зря"},
    {"No cheats available.","Читы недоступны."},
    {"Not a Scratch","Без единой царапины"},
    {"Not connected","Не подключён"},
    {"Not used","Не используется"},
    {"Nothing playing","Ничего не воспроизводится"},
    {"Nov","Ноя"},
    {"Ocean","Океан"},
    {"Oct","Окт"},
    {"Off","Выкл."},
    {"Off (achievements on)","Выкл. (достижения включены)"},
    {"Off: ","Выкл.: "},
    {"Off: he keeps rising, as in the original All-Stars. (BMF54123's brick fix.)","Выкл.: Марио продолжает подниматься, как в оригинальной All-Stars. (Исправление блоков BMF54123.)"},
    {"On","Вкл."},
    {"On-Screen Controls","Экранное управление"},
    {"On: ","Вкл.: "},
    {"On: earn achievements; cheats, level select, fast forward and rewind are off. Off: those come back.","Вкл.: можно получать достижения, но читы, выбор уровня, ускорение и перемотка отключены. Выкл.: эти функции снова доступны."},
    {"On: synchronise with the display. Off: show frames at the game's own 60 fps (best with G-SYNC / FreeSync).","Вкл.: синхронизация с экраном. Выкл.: вывод кадров с исходной частотой игры 60 FPS (лучше использовать с G-SYNC / FreeSync)."},
    {"One player, or Mario and Luigi at once (Luigi on controller 2), as the ","Один игрок или Марио и Луиджи вместе (Луиджи на втором геймпаде), как в режиме "},
    {"One player, or Mario and Luigi at once (Luigi on controller 2), as the title screen's CO-OP GAME.","Один игрок или Марио и Луиджи вместе (Луиджи на втором геймпаде), как в режиме CO-OP GAME."},
    {"Open Covers Folder","Открыть папку обложек"},
    {"Open MSU-1 Folder","Открыть папку MSU-1"},
    {"Open a chest in a Toad House.","Откройте сундук в доме Тоада."},
    {"Opens Menu","Открывает меню"},
    {"Opens Menu: Select brings up this menu; the game's own Select is on the left stick button or Menu > Press Select In Game.","«Открывает меню»: кнопка Select открывает это меню. Игровая кнопка Select назначена на нажатие левого стика или находится в меню: «Нажмите Select в игре»."},
    {"Options","Настройки"},
    {"Original","Оригинал"},
    {"Original Timing","Оригинальный тайминг"},
    {"Overworld","Поверхность"},
    {"P-Switch","Переключатель P"},
    {"PC Edition","Издание для ПК"},
    {"PC port by Darhkfox","Версия для ПК: Darhkfox"},
    {"POW!","БАМ!"},
    {"Packed Inventory","Полный инвентарь"},
    {"Pad ","Геймпад "},
    {"Paused","Пауза"},
    {"Peach","Пич"},
    {"Peach Found","Пич найдена"},
    {"Permanent invincibility: touching enemies defeats them.","Постоянная неуязвимость: прикосновение к врагам побеждает их."},
    {"Permanent starman invincibility: touch enemies to defeat them.","Постоянная неуязвимость звезды: касайтесь врагов, чтобы побеждать их."},
    {"Phanto Menace","Угроза Фанто"},
    {"Pick up a key and wake a Phanto.","Подберите ключ и разбудите Фанто."},
    {"Pipe Intro","Вход в трубу"},
    {"Pixel Shape","Форма пикселя"},
    {"Place Super Mario All-Stars (USA).sfc","Поместите Super Mario All-Stars (USA).sfc"},
    {"Play Next","Следующая"},
    {"Play Next moves on when a song ends (looping songs after 2 minutes).","«Следующая» запускает следующую композицию после завершения текущей (зацикленные композиции переключаются через 2 минуты)."},
    {"Play with achievements","Играть с достижениями"},
    {"Player ","Игрок "},
    {"Player 1 Joypad","Геймпад игрока 1"},
    {"Player 1 Keyboard","Клавиатура игрока 1"},
    {"Player 1 Uses","Устройство игрока 1"},
    {"Player 2 Joypad","Геймпад игрока 2"},
    {"Player 2 Keyboard","Клавиатура игрока 2"},
    {"Player 2 Uses","Устройство игрока 2"},
    {"Player Two","Второй игрок"},
    {"Players","Игроки"},
    {"Playing","Воспроизводится"},
    {"Plays once","Один раз"},
    {"Pocket (Green)","Карманный (зелёный)"},
    {"Pocket Change","Мелочь в кармане"},
    {"Press A, then the button to use with Back held.","Нажмите A, затем нужную кнопку, удерживая Back."},
    {"Press A, then the controller button to use.","Нажмите A, затем кнопку геймпада, которую нужно назначить."},
    {"Press Back for the menu","Нажмите Back, чтобы открыть меню"},
    {"Press Enter / A to change.","Нажмите Enter / A, чтобы изменить назначение."},
    {"Press Select In Game","Нажмите Select в игре"},
    {"Press Select or Esc for the menu","Нажмите Select или Esc, чтобы открыть меню"},
    {"Primary","Основной"},
    {"Progress is kept only if the game saved it.","Прогресс сохраняется, только если игра успела его записать."},
    {"Protanopia","Протанопия"},
    {"Put PNG or JPG pictures in a covers folder beside the .xex: smb1, lostlevels, smb2, ","Поместите изображения PNG или JPG в папку covers рядом с .xex: smb1, lostlevels, smb2, "},
    {"Put a pack in its own folder in the msu folder: its MSU-1 patch (.bps or .ips) and its tracks (.pcm), then come back here.","Поместите набор в отдельную папку внутри msu: туда нужно положить патч MSU-1 (.bps или .ips) и звуковые дорожки (.pcm), затем вернитесь сюда."},
    {"Q / E or LB / RB switch collection","Q / E или LB / RB — сменить сборник"},
    {"Quit","Выход"},
    {"Quit to Desktop","Выйти на рабочий стол"},
    {"Quit?","Выйти?"},
    {"ROM found","ROM найдена"},
    {"ROM not found","ROM не найдена"},
    {"ROM not found - see the game cards","ROM не найдена — проверьте карточки игр"},
    {"Re-anchor HUD","Закрепить интерфейс"},
    {"Reach World 8.","Доберитесь до мира 8."},
    {"Reach World 9 by finishing the game without a warp zone.","Попадите в мир 9, завершив игру без труб-переходов."},
    {"Reduce sprite flicker by lifting the 32 sprites per line hardware limit.","Уменьшает мерцание спрайтов, снимая аппаратное ограничение в 32 спрайта на строку."},
    {"Remove Sprite Limit","Убрать ограничение спрайтов"},
    {"Repeat","Повтор"},
    {"Rescue princesses, defeat the bosses, find secrets and pull off tricky moves.","Спасайте принцесс, побеждайте боссов, находите секреты и выполняйте сложные приёмы."},
    {"Rescue the Princess in World 8-4.","Спасите принцессу в мире 8-4."},
    {"Reset Game","Перезапустить игру"},
    {"Reset Picture Settings","Сбросить настройки изображения"},
    {"Reset the game?","Перезапустить игру?"},
    {"Restart With This Pack","Перезапустить с этим набором"},
    {"Restore Default Controls","Восстановить управление по умолчанию"},
    {"Restore the snapshot in the selected slot.","Загрузить состояние игры из выбранного слота."},
    {"Resume","Продолжить"},
    {"Retro","Ретро"},
    {"RetroArch slang shader presets (.slangp) from the 'shaders' folder next to the game, in place of the filter above (and the colour settings).","Пресеты шейдеров RetroArch (.slangp) из папки shaders рядом с игрой; заменяют фильтр выше и настройки цвета."},
    {"Return the wands of all seven kings.","Верните жезлы всем семи королям."},
    {"Return to Launcher","Вернуться на главный экран"},
    {"Return to the game.","Вернуться в игру."},
    {"Return to the launcher","Вернуться на главный экран"},
    {"Return to the launcher?","Вернуться на главный экран?"},
    {"Rewind","Перемотка назад"},
    {"Rewind (hold)","Перемотка назад (удерживать)"},
    {"Right Confirms","Подтверждение правой кнопкой"},
    {"Rock Breaker","Крушитель скал"},
    {"Rock Lobster","Каменный краб"},
    {"Royal Fanfare","Королевская фанфара"},
    {"Royal Rescue","Королевское спасение"},
    {"SMB1 & Lost Levels","SMB1 и «Затерянные уровни»"},
    {"SMB2's climbing areas, SMB3's vertical areas and its battle game wrap round at the edges of the 4:3 picture: dim the widescreen sides there, so it's clear where the play space ends.","В зонах подъёма SMB2, вертикальных уровнях SMB3 и режиме битвы SMB3 игровая область 4:3 зацикливается по краям. Затемнение боковых областей широкого экрана помогает видеть границы игрового пространства."},
    {"SMB3 Courses","Уровни SMB3"},
    {"SMB3 World Maps","Карты мира SMB3"},
    {"Same Old Story","Старая история"},
    {"Saturation","Насыщенность"},
    {"Save State","Сохранить состояние"},
    {"Save a snapshot of the game to the selected slot.","Сохранить состояние игры в выбранный слот."},
    {"Save state","Состояние сохранения"},
    {"Save states","Состояния сохранения"},
    {"Save states still work. Turn achievements off any time in Options.","Сохранения состояний работают. Достижения можно отключить в настройках."},
    {"Save your settings and exit.","Сохранить настройки и выйти."},
    {"Scaling","Масштабирование"},
    {"Scanline / Effect Strength","Сила скан-линий / эффекта"},
    {"Score 1,000,000 points in one game (a game over resets the score).","Наберите 1 000 000 очков за одну игру (после проигрыша счёт сбрасывается)."},
    {"Score 100,000 points.","Наберите 100 000 очков."},
    {"Screen Curvature","Кривизна экрана"},
    {"Screenshot failed","Не удалось сделать снимок экрана"},
    {"Screenshot saved","Снимок экрана сохранён"},
    {"Secret World 9","Секретный мир 9"},
    {"Secret:","Секрет:"},
    {"Secret: ","Секрет: "},
    {"Select Button","Кнопка Select"},
    {"Send the controller's Select button to the game, e.g. while paused to open the All-Stars save menu.","Передать игре кнопку Select геймпада, например, чтобы открыть меню сохранений All-Stars во время паузы."},
    {"Sep","Сен"},
    {"Sepia","Сепия"},
    {"Seven Figures","Семь цифр"},
    {"Shadow","Тень"},
    {"Sharp Bilinear","Чёткая билинейная"},
    {"Sharp Bilinear keeps pixels crisp without uneven sizes.","Чёткая билинейная фильтрация сохраняет резкость пикселей без неравномерного размера."},
    {"Sharper motion: a black frame between the game's frames, like a CRT. Needs a 120 Hz screen (or 180 / 240 Hz) and VSync; the picture gets darker.","Более чёткое движение: между кадрами игры вставляется чёрный кадр, как на ЭЛТ. Требуется экран 120 Гц (или 180/240 Гц) и VSync; изображение станет темнее."},
    {"Shifts colours so they are easier to tell apart with colour blindness.","Изменяет оттенки, чтобы их было легче различать при нарушениях цветового зрения."},
    {"Shooting Star","Падающая звезда"},
    {"Short Fanfare","Короткая фанфара"},
    {"Short Jingle 1","Короткая мелодия 1"},
    {"Short Jingle 2","Короткая мелодия 2"},
    {"Short Jingle 3","Короткая мелодия 3"},
    {"Shortcut","Короткий путь"},
    {"Show FPS","Показывать FPS"},
    {"Side Borders","Боковые поля"},
    {"Simulated curved CRT glass.","Имитация изогнутого стекла ЭЛТ."},
    {"Six Figures","Шесть цифр"},
    {"Skid","Торможение"},
    {"Slang Shader","Шейдер Slang"},
    {"Slot","Слот"},
    {"Slot ","Слот "},
    {"Smash a rock on the map with a Hammer.","Разбейте молотом камень на карте."},
    {"Smooth (Bilinear)","Сглаживание (билинейная)"},
    {"Smoother motion on 100 Hz and faster screens: the refreshes between the game's 60 frames show in-between pictures (scrolling and sprites part of the way). The game still runs at 60; the picture is one frame later. With VSync off (G-SYNC / FreeSync) they're shown at the screen's rate. Not with Black Frame Insertion.","Более плавное изображение на экранах от 100 Гц: между 60 кадрами игры показываются промежуточные кадры (частично сдвинутые фон и спрайты). Игра по-прежнему работает на 60 FPS; изображение задерживается на один кадр. При выключенном VSync (G-SYNC / FreeSync) кадры выводятся с частотой экрана. Несовместимо со вставкой чёрных кадров."},
    {"Snake Charmer","Заклинатель змей"},
    {"Sound Bank","Группа звуков"},
    {"Sound Effect A","Звуковой эффект A"},
    {"Sound Effect B","Звуковой эффект B"},
    {"Sound Effect C","Звуковой эффект C"},
    {"Sound Effects Volume","Громкость звуковых эффектов"},
    {"Sound Select","Выбор звука"},
    {"Spade Bonus Game","Бонусная игра с пиками"},
    {"Speed","Скорость"},
    {"Speedy Plumber","Быстрый водопроводчик"},
    {"Square (1:1)","Квадрат (1:1)"},
    {"Star Power","Сила звезды"},
    {"Starman","Звёздный герой"},
    {"Starring Mario & Luigi","В главных ролях Марио и Луиджи"},
    {"Starring Mario, Luigi, Toad & Peach","В главных ролях Марио, Луиджи, Тоад и Пич"},
    {"Start","Старт"},
    {"Start every area with the maximum four-heart life meter.","Начинайте каждую область с четырьмя сердцами."},
    {"Start this game again from its save files, as at power-on.","Запустить игру заново с её файлов сохранения, как после включения консоли."},
    {"Starting","Запуск"},
    {"Starting...","Запуск…"},
    {"Starting…","Запуск…"},
    {"Starts the game again from its title with the chosen music pack (or none).","Перезапускает игру с заставки с выбранным музыкальным набором (или без него)."},
    {"Starts when you next start a game. ","Запустится при следующем запуске игры. "},
    {"State","Состояние"},
    {"State ","Состояние "},
    {"Stick Deadzone","Мёртвая зона стика"},
    {"Stocked Item Box","Полный ящик предметов"},
    {"Stone Cold","Каменное спокойствие"},
    {"Stop","Стоп"},
    {"Storybook","Книжный"},
    {"Strength of the CRT and LCD effects.","Сила эффектов ЭЛТ и ЖК-дисплея."},
    {"Stretch","Растянуть"},
    {"Subspace","Подпространство"},
    {"Super Jump","Суперпрыжок"},
    {"Super Mario All-Stars","Super Mario All-Stars"},
    {"Super Mario All-Stars (USA) ROM","ROM Super Mario All-Stars (USA)"},
    {"Super Mario All-Stars (USA).sfc in a","Super Mario All-Stars (USA).sfc в папку"},
    {"Super Mario All-Stars ROM found","ROM Super Mario All-Stars найдена"},
    {"Super Mario All-Stars is © Nintendo.","Super Mario All-Stars — © Nintendo."},
    {"Super Mario All-Stars: one card, the cartridge's own title and game select. The Four Games: a card for each, straight to its save files.","Super Mario All-Stars: одна карточка с оригинальным названием сборника и выбором игры. «Четыре игры»: отдельная карточка каждой игры с переходом к её сохранениям."},
    {"Super Mario Bros.","Super Mario Bros."},
    {"Super Mario Bros. & The Lost Levels","Super Mario Bros. и «Затерянные уровни»"},
    {"Super Mario Bros. 2","Super Mario Bros. 2"},
    {"Super Mario Bros. 3","Super Mario Bros. 3"},
    {"Super Mario Bros. 3: Courses","Super Mario Bros. 3: уровни"},
    {"Super Mario Bros. 3: World Maps","Super Mario Bros. 3: карты мира"},
    {"Super Mario Bros. Title","Заставка Super Mario Bros."},
    {"Super Mario Bros. and The Lost Levels: breaking a brick from below sends Mario back down, as on the NES. Off: he keeps rising, as in the original All-Stars. (BMF54123's brick fix.)","Super Mario Bros. и The Lost Levels: удар снизу по блоку возвращает Марио вниз, как на NES. Выкл.: он продолжает подниматься, как в оригинальной All-Stars. (Исправление блока BMF54123.)"},
    {"Super Mario Bros.: The Lost Levels","Super Mario Bros.: Затерянные уровни"},
    {"Super Nintendo classics","Классика Super Nintendo"},
    {"Take Screenshot","Сделать снимок экрана"},
    {"Tanooki Time","Время Тануки"},
    {"Tap here to choose your","Коснитесь здесь, чтобы выбрать"},
    {"Tap: Game Select  -  Hold: Menu","Нажатие: выбор игры — удержание: меню"},
    {"Thank You Mario!","Спасибо, Марио!"},
    {"That level can't be started in this version of the game.","Этот уровень нельзя запустить в данной версии игры."},
    {"The End of Bowser","Конец Боузера"},
    {"The Four Games","Четыре игры"},
    {"The Long Way Round","Долгий путь"},
    {"The Lost Levels","Затерянные уровни"},
    {"The Lost Levels Title","Заставка The Lost Levels"},
    {"The P-meter is always charged.","Шкала P всегда заполнена."},
    {"The Very End","Самый конец"},
    {"The cards show your own cover pictures in place of their live previews; a card without one keeps its ","На карточках отображаются ваши обложки вместо предварительного просмотра; если обложки нет, сохраняется "},
    {"The cards show your own cover pictures in place of their live previews; a card without one keeps its preview. ","На карточках вместо предварительного просмотра показываются ваши обложки; если обложки нет, остаётся предварительный просмотр. "},
    {"The cover fills its card's square frame, its edges trimmed ","Обложка заполняет квадрат карточки, края обрезаются "},
    {"The game starts again from its title. Progress since your last save is lost.","Игра перезапустится с заставки. Прогресс после последнего сохранения будет потерян."},
    {"The game's own buttons are set by their TYPE A / TYPE B and Button Bindings.","Игровые кнопки задаются типами TYPE A / TYPE B и в настройках назначений."},
    {"The games' music (and a music pack's). 0% turns the music off and keeps the sound effects.","Музыка игр (и музыкального набора). При 0% музыка отключается, звуковые эффекты остаются."},
    {"The launcher's background is your own picture, filling the screen. ","Фоном главного экрана служит ваше изображение на весь экран. "},
    {"The level timer stays at 400.","Таймер уровня всегда показывает 400."},
    {"The music pack's songs (chosen in Options > Audio), or the originals. Songs the pack doesn't have play the original.","Композиции из музыкального набора (выбранного в «Настройки» > «Звук») или оригинальные темы. Если в наборе нет нужной композиции, воспроизводится оригинал."},
    {"Themed Dark","Тёмная тема"},
    {"This port contains no game data: it runs from your own ROM.","Порт не содержит игровых данных: для запуска нужна ваша ROM."},
    {"This state was saved while achievements weren't counting","Это состояние сохранено при отключённых достижениях"},
    {"This state was saved while achievements weren't counting: they count again after ","Это состояние сохранено при отключённых достижениях; их учёт возобновится после "},
    {"Through the Door","За дверью"},
    {"Title","Заставка"},
    {"Title Theme","Главная тема"},
    {"To keep them fair, while achievements are on","Для честной игры при включённых достижениях"},
    {"Toad","Тоад"},
    {"Toad House","Дом Тоада"},
    {"Toad's Treasure","Сокровище Тоада"},
    {"Toggle cheats for each game. They apply immediately.","Включать и отключать читы для каждой игры. Изменения применяются сразу."},
    {"Top of the Pole","На самой верхушке"},
    {"Touch screen","Сенсорный экран"},
    {"Track ","Композиция "},
    {"Tracks","Композиции"},
    {"Travel forward through a warp zone.","Переместитесь вперёд через трубу-переход."},
    {"Travel through a warp zone.","Воспользуйтесь трубой-переходом."},
    {"Tritanopia","Тританопия"},
    {"Turn achievements off","Отключить достижения"},
    {"Turn to stone in the Tanooki Suit.","Превратитесь в камень в костюме Тануки."},
    {"Two-Player Co-op","Игра вдвоём"},
    {"Underground","Подземелье"},
    {"Underwater","Под водой"},
    {"Unknown game","Неизвестная игра"},
    {"Unlock every other achievement.","Откройте все остальные достижения."},
    {"Untouchable","Неуязвимый"},
    {"Update available","Доступно обновление"},
    {"Update available: v","Доступно обновление: v"},
    {"Updates","Обновления"},
    {"Use a Music Box on the map.","Используйте музыкальную шкатулку на карте."},
    {"VSync","Вертикальная синхронизация"},
    {"Veggie Tales","Овощные истории"},
    {"Victory","Победа"},
    {"Virtual (Red)","Виртуальный (красный)"},
    {"Visit it on a phone or a computer.","Откройте страницу на телефоне или компьютере."},
    {"Vivid","Насыщенный"},
    {"Volume","Громкость"},
    {"Volume, latency and custom soundtracks (MSU-1 music packs).","Громкость, задержка и собственные саундтреки (наборы музыки MSU-1)."},
    {"Wake Up!","Проснись!"},
    {"Warp","Переход"},
    {"Warp Ahead","Переход вперёд"},
    {"Warp Whistle","Волшебная флейта"},
    {"Warp Zone","Зона переходов"},
    {"Warp ahead through a jar.","Переместитесь вперёд через кувшин."},
    {"Warp straight to World 8.","Перейдите прямо в мир 8."},
    {"Wart","Варт"},
    {"Wear the Frog Suit.","Наденьте костюм лягушки."},
    {"Wear the Hammer Suit.","Наденьте костюм молота."},
    {"Wear the Tanooki Suit.","Наденьте костюм Тануки."},
    {"What fills the screen where the game has nothing to show (menus, 4:3).","Чем заполнять экран там, где игра ничего не отображает (меню, режим 4:3)."},
    {"Where music packs go: an msu folder beside the .xex, one folder per pack.","Музыкальные наборы хранятся в папке msu рядом с .xex — каждый набор в отдельной папке."},
    {"Which face button chooses in the menus and the launcher: the bottom one (A on an Xbox pad), or the right one (A on a Nintendo pad); the other goes back. The games' own buttons are set by their TYPE A / TYPE B and Button Bindings.","Какая кнопка действия подтверждает выбор в меню и на главном экране: нижняя (A на геймпаде Xbox) или правая (A на геймпаде Nintendo). Другая кнопка возвращает назад. Игровые кнопки задаются типами TYPE A / TYPE B и в настройках назначений."},
    {"While Touching","При касании"},
    {"While Touching: shown once you touch the screen, hidden when a controller or keyboard is used.","«При касании»: элементы появляются при касании экрана и скрываются при использовании геймпада или клавиатуры."},
    {"Who made this port, and where to find them.","Авторы порта и ссылки на их страницы."},
    {"Whole Cover","Вся обложка"},
    {"Widescreen Enemies","Враги в широком экране"},
    {"Widescreen shows more of each level to the left and right. Auto matches your display.","Широкий экран показывает больше уровня слева и справа. Авто подстраивается под ваш экран."},
    {"Win an extra life at the Bonus Chance.","Выиграйте дополнительную жизнь в бонусной игре."},
    {"Window Size","Размер окна"},
    {"Window height as a multiple of the original 224 lines.","Высота окна в кратных величинах от исходных 224 строк."},
    {"Windowed","В окне"},
    {"Wings of Wonder","Крылья чуда"},
    {"With the raccoon or tanooki suit you can fly for as long as you like.","В костюме енота или Тануки можно летать сколько угодно."},
    {"World ","Мир "},
    {"World 1: Grass Land","Мир 1: Травяная страна"},
    {"World 2: Desert Land","Мир 2: Пустыня"},
    {"World 3: Water Land","Мир 3: Водная страна"},
    {"World 4: Giant Land","Мир 4: Страна великанов"},
    {"World 5: Sky Land","Мир 5: Небесная страна"},
    {"World 5: Upper Sky","Мир 5: Верхнее небо"},
    {"World 6: Ice Land","Мир 6: Ледяная страна"},
    {"World 7: Pipe Land","Мир 7: Страна труб"},
    {"World 8: Dark Land","Мир 8: Тёмная страна"},
    {"World Clear","Мир пройден"},
    {"World Map","Карта мира"},
    {"Wrong Castle","Ложный замок"},
    {"Wrong Way!","Не туда!"},
    {"Xbox 360 Edition","Издание для Xbox 360"},
    {"Xbox 360 port","Порт для Xbox 360"},
    {"Yes","Да"},
    {"You have the latest version","Установлена последняя версия"},
    {"Your life meter is always full.","Полоса здоровья всегда заполнена."},
    {"all of it, with dark bars beside a tall one.","целиком, а по бокам вертикальной обложки остаются тёмные полосы."},
    {"in the game folder or a \"roms\" folder","в папку игры или в папку \"roms\""},
    {"is empty","пусто"},
    {"is not compatible","несовместимо"},
    {"loaded","загружено"},
    {"preview. ","предварительный просмотр. "},
    {"saved","сохранено"},
    {"smb3 and allstars (the single card), and background.","smb3 и allstars (единая карточка), а также background."},
    {"title screen's CO-OP GAME.","CO-OP GAME на главном экране."},
    {"unbound","Не назначено"},
    {"unplugged","отключён"},
    {"v","v"},
    {"v available","v доступна"},
    {"♫ Playing","♫ Воспроизведение"}
  };
  const auto* const kRuEnd = kRu + sizeof(kRu) / sizeof(kRu[0]);
  const auto found = std::lower_bound(kRu, kRuEnd, value,
      [](const std::pair<const char*, const char*>& entry, const std::string& key) {
        return std::strcmp(entry.first, key.c_str()) < 0;
      });
  if (found != kRuEnd && value == found->first) return found->second;
  std::string out = value;
  const std::pair<const char*, const char*> replacements[] = {
    {"Choose the save-state slot (", "Выберите слот сохранения ("},
    {" saves, ", " — сохранить, "},
    {" loads in game).", " — загрузить в игре)."},
    {"Pad ", "Геймпад "},
    {" Joypad", " Геймпад"},
    {" Keyboard", " Клавиатура"},
    {"Choose Cover: ", "Выбрать обложку: "},
    {"Secret: ", "Секрет: "},
    {"Slot ", "Слот "},
    {"State ", "Состояние "},
    {"World ", "Мир "},
    {"Track ", "Композиция "},
    {"Player ", "Игрок "},
    {"File ", "Файл "},
    {" of ", " из "},
    {" unlocked", " открыто"},
    {" saved", " сохранено"},
    {" loaded", " загружено"},
    {"Checking...", "Проверка..."},
    {"is empty", "пусто"},
    {"is not compatible", "несовместимо"},
    {" (achievements on)", " (достижения включены)"},
    {"Playing ", "Воспроизводится "},
    {"Not used: ", "Не используется: "}
  };
  for (const auto& p : replacements) {
    size_t at = 0;
    while ((at = out.find(p.first, at)) != std::string::npos) {
      out.replace(at, std::strlen(p.first), p.second);
      at += std::strlen(p.second);
    }
  }
  return out;
}
#endif

// The palette (as in the Mickey & Donald Collection's menus).
ColorF rgb(uint32_t c, float a = 1.0f) {
  return colorF(((c >> 16) & 0xff) / 255.0f, ((c >> 8) & 0xff) / 255.0f, (c & 0xff) / 255.0f, a);
}
ColorF withA(ColorF c, float a) { return colorF(c.r, c.g, c.b, c.a * a); }
ColorF mix(ColorF x, ColorF y, float t) {
  return colorF(x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t, x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t);
}
const uint32_t kPanel = 0x12151C, kCrumb = 0x8A93A6, kSub = 0xB7BFCE, kText = 0xD4DAE6, kDim = 0x5A6070,
               kValue = 0xA9B3C6, kOff = 0x3A404E, kKnob = 0xF4F6FA, kHint = 0xC9D0DC, kKeys = 0x7C8598,
               kGold = 0xF2C14E;
constexpr float kLine = 1.33f;  // Segoe UI line height per pixel of font size

// Retro's built-in 5x7 pixel font is ASCII-only. Draw Cyrillic strings using
// the bundled scalable font atlas instead of substituting every glyph with '?'.
bool hasCyrillic(const std::wstring& s) {
  for (wchar_t c : s)
    if (c >= 0x0400 && c <= 0x045F) return true;
  return false;
}

// Each style's colours (the panel and what's on it).
struct Look {
  uint32_t panel, crumb, sub, text, value, dim, off, knob, hint, keys, rowSel, toastBg, toastText;
  float panelAlpha;
};
const Look kLooks[Menu::kStyleCount] = {
    // Storybook: a cream card with a dark brown outline
    {0xFFF8E4, 0x9A7A58, 0x6B4E32, 0x3A1D0E, 0x6B4E32, 0xBFAE94, 0xD9CBAE, 0xFFFFFF, 0x5A4028, 0x9A7A58, 0x3A1D0E,
     0xFFF8E4, 0x3A1D0E, 0.97f},
    // Retro: black, white text, gold for what's chosen
    {0x000000, 0x7C7C7C, 0xBCBCBC, 0xFCFCFC, 0xFCFCFC, 0x5C5C5C, 0x3C3C3C, 0xFCFCFC, 0xFCFCFC, 0x7C7C7C, 0xFCBC3C,
     0x000000, 0xFCFCFC, 0.94f},
    // Themed Dark and Classic: the dark panel
    {kPanel, kCrumb, kSub, kText, kValue, kDim, kOff, kKnob, kHint, kKeys, 0xFFFFFF, 0x181C26, 0xFFFFFF, 0.918f},
    {kPanel, kCrumb, kSub, kText, kValue, kDim, kOff, kKnob, kHint, kKeys, 0xFFFFFF, 0x181C26, 0xFFFFFF, 0.918f},
};
constexpr uint32_t kInk = 0x3A1D0E;    // (Storybook's outlines)
constexpr uint32_t kRetroGold = 0xFCBC3C, kBrick = 0xC84C0C;

// The pixel font: 5x7, rows top to bottom, bit 4 the left column. Upper case
// (lower case is drawn as upper, as the games' own text is).
struct PixelChar {
  wchar_t c;
  uint8_t rows[7];
};
const PixelChar kPixelFont[] = {
    {L' ', {0, 0, 0, 0, 0, 0, 0}},        {L'!', {4, 4, 4, 4, 4, 0, 4}},          {L'"', {10, 10, 0, 0, 0, 0, 0}},
    {L'#', {10, 31, 10, 10, 10, 31, 10}}, {L'%', {24, 25, 2, 4, 8, 19, 3}},       {L'&', {12, 18, 20, 8, 21, 18, 13}},
    {L'\'', {4, 4, 0, 0, 0, 0, 0}},       {L'(', {2, 4, 8, 8, 8, 4, 2}},          {L')', {8, 4, 2, 2, 2, 4, 8}},
    {L'*', {0, 4, 21, 14, 21, 4, 0}},     {L'+', {0, 4, 4, 31, 4, 4, 0}},         {L',', {0, 0, 0, 0, 12, 4, 8}},
    {L'-', {0, 0, 0, 31, 0, 0, 0}},       {L'.', {0, 0, 0, 0, 0, 12, 12}},        {L'/', {1, 1, 2, 4, 8, 16, 16}},
    {L'0', {14, 17, 19, 21, 25, 17, 14}}, {L'1', {4, 12, 4, 4, 4, 4, 14}},        {L'2', {14, 17, 1, 2, 4, 8, 31}},
    {L'3', {30, 1, 1, 14, 1, 1, 30}},     {L'4', {2, 6, 10, 18, 31, 2, 2}},       {L'5', {31, 16, 30, 1, 1, 17, 14}},
    {L'6', {6, 8, 16, 30, 17, 17, 14}},   {L'7', {31, 1, 2, 4, 8, 8, 8}},         {L'8', {14, 17, 17, 14, 17, 17, 14}},
    {L'9', {14, 17, 17, 15, 1, 2, 12}},   {L':', {0, 12, 12, 0, 12, 12, 0}},      {L';', {0, 12, 12, 0, 12, 4, 8}},
    {L'<', {2, 4, 8, 16, 8, 4, 2}},       {L'=', {0, 0, 31, 0, 31, 0, 0}},        {L'>', {8, 4, 2, 1, 2, 4, 8}},
    {L'?', {14, 17, 1, 2, 4, 0, 4}},      {L'@', {14, 17, 23, 21, 23, 16, 14}},   {L'A', {14, 17, 17, 31, 17, 17, 17}},
    {L'B', {30, 17, 17, 30, 17, 17, 30}}, {L'C', {14, 17, 16, 16, 16, 17, 14}},   {L'D', {30, 17, 17, 17, 17, 17, 30}},
    {L'E', {31, 16, 16, 30, 16, 16, 31}}, {L'F', {31, 16, 16, 30, 16, 16, 16}},   {L'G', {14, 17, 16, 23, 17, 17, 15}},
    {L'H', {17, 17, 17, 31, 17, 17, 17}}, {L'I', {14, 4, 4, 4, 4, 4, 14}},        {L'J', {7, 2, 2, 2, 2, 18, 12}},
    {L'K', {17, 18, 20, 24, 20, 18, 17}}, {L'L', {16, 16, 16, 16, 16, 16, 31}},   {L'M', {17, 27, 21, 21, 17, 17, 17}},
    {L'N', {17, 17, 25, 21, 19, 17, 17}}, {L'O', {14, 17, 17, 17, 17, 17, 14}},   {L'P', {30, 17, 17, 30, 16, 16, 16}},
    {L'Q', {14, 17, 17, 17, 21, 18, 13}}, {L'R', {30, 17, 17, 30, 20, 18, 17}},   {L'S', {15, 16, 16, 14, 1, 1, 30}},
    {L'T', {31, 4, 4, 4, 4, 4, 4}},       {L'U', {17, 17, 17, 17, 17, 17, 14}},   {L'V', {17, 17, 17, 17, 17, 10, 4}},
    {L'W', {17, 17, 17, 21, 21, 21, 10}}, {L'X', {17, 17, 10, 4, 10, 17, 17}},    {L'Y', {17, 17, 10, 4, 4, 4, 4}},
    {L'Z', {31, 1, 2, 4, 8, 16, 31}},     {L'[', {14, 8, 8, 8, 8, 8, 14}},        {L']', {14, 2, 2, 2, 2, 2, 14}},
    {L'_', {0, 0, 0, 0, 0, 0, 31}},       {0x2191, {4, 14, 21, 4, 4, 4, 4}},      {0x2193, {4, 4, 4, 4, 21, 14, 4}},
    {0x2190, {0, 4, 8, 31, 8, 4, 0}},     {0x2192, {0, 4, 2, 31, 2, 4, 0}},       {0x25C0, {2, 6, 14, 30, 14, 6, 2}},
    {0x25B6, {8, 12, 14, 15, 14, 12, 8}}, {0x2713, {0, 1, 1, 2, 18, 12, 4}},      {0x2022, {0, 0, 14, 14, 14, 0, 0}},
    {0x266B, {15, 9, 9, 9, 27, 27, 0}},   {0x00D7, {0, 17, 10, 4, 10, 17, 0}},
};

const PixelChar* pixelChar(wchar_t c) {
  if (c >= L'a' && c <= L'z') c = (wchar_t)(c - 32);
  if (c == 0xE9 || c == 0xC9) c = L'E';  // (é)
  if (c == 0x2019) c = L'\'';
  if (c == 0x2013 || c == 0x2014) c = L'-';
  for (const PixelChar& p : kPixelFont)
    if (p.c == c) return &p;
  return nullptr;
}

// What the pixel font writes for characters it has no picture of.
std::wstring pixelString(const std::wstring& s) {
  std::wstring o;
  for (wchar_t c : s) {
    if (c == 0x2026) o += L"...";
    else if (c == 0xAB) o += L"<<";
    else if (c == 0xBB) o += L">>";
    else if (c == 0x24B6) o += L"(A)";
    else if (c == 0x24B7) o += L"(B)";
    else if (c == 0x24CE) o += L"(Y)";
    else if (c == 0x24CD) o += L"(X)";
    else if (pixelChar(c)) o += c;
    else o += L'?';
  }
  return o;
}
}  // namespace

float Menu::pixelMeasure(const std::wstring& s, float size) {
  const std::wstring t = pixelString(s);
  return t.empty() ? 0.0f : (t.size() * 6 - 1) * (size / 9.0f);
}

void Menu::pixelText(const std::wstring& s, RectF r, float size, ColorF c, TextAlign align, ParaAlign palign) {
  const std::wstring t = pixelString(s);
  const float cell = size / 9.0f;  // (7 rows and the line's gaps in a font size)
  const float w = pixelMeasure(s, size), h = 7 * cell;
  float x = align == kAlignTrailing ? r.right - w : align == kAlignCenter ? (r.left + r.right - w) * 0.5f : r.left;
  float y = palign == kParaNear ? r.top : palign == kParaFar ? r.bottom - h : (r.top + r.bottom - h) * 0.5f;
  for (wchar_t ch : t) {
    const PixelChar* g = pixelChar(ch);
    if (g && x + 5 * cell <= r.right + cell * 0.5f && x >= r.left - cell * 0.5f) {
      for (int row = 0; row < 7; row++) {
        const uint8_t bits = g->rows[row];
        for (int col = 0; col < 5;) {
          if (!((bits >> (4 - col)) & 1)) {
            col++;
            continue;
          }
          int run = col;
          while (run < 5 && ((bits >> (4 - run)) & 1)) run++;
          cv_->fillRect(rectF(std::round(x + col * cell), std::round(y + row * cell), std::round(x + run * cell),
                              std::round(y + (row + 1) * cell)),
                        c);
          col = run;
        }
      }
    }
    x += 6 * cell;
  }
}

void Menu::displayText(const std::wstring& s, RectF r, float size, ColorF fill, ColorF edge, float edgeW,
                       TextAlign align) {
  if (!cv_) return;
  if (style == kRetro && !hasCyrillic(s)) {
    pixelText(s, r, size, fill, align, kParaCenter);
    return;
  }
  if (edgeW > 0) {  // (an outline: the text drawn around it first)
    for (int k = 0; k < 8; k++) {
      const float ang = k * 3.14159265f / 4;
      cv_->titleText(s, rectF(r.left + std::cos(ang) * edgeW, r.top + std::sin(ang) * edgeW,
                              r.right + std::cos(ang) * edgeW, r.bottom + std::sin(ang) * edgeW),
                     size, edge, align);
    }
    cv_->titleText(s, rectF(r.left, r.top + edgeW * 1.4f, r.right, r.bottom + edgeW * 1.4f), size, edge, align);
  }
  cv_->titleText(s, r, size, fill, align);
}

float Menu::displayMeasure(const std::wstring& s, float size) {
  if (!cv_ || s.empty()) return 0.0f;
  return style == kRetro && !hasCyrillic(s) ? pixelMeasure(s, size) : cv_->measureTitle(s, size);
}

void Menu::drawBricks(RectF r, ColorF brick, ColorF mortar, float bh, float a) {
  cv_->fillRect(r, withA(mortar, a));
  const float bw = bh * 2.0f, gap = std::max(1.0f, bh * 0.12f);
  int rowN = 0;
  for (float y = r.top; y < r.bottom; y += bh, rowN++) {
    const float off = (rowN & 1) ? bw * 0.5f : 0.0f;
    for (float x = r.left - off; x < r.right; x += bw) {
      RectF b = rectF(std::max(r.left, x + gap * 0.5f), y + gap * 0.5f, std::min(r.right, x + bw - gap * 0.5f),
                      std::min(r.bottom, y + bh - gap * 0.5f));
      if (b.right > b.left && b.bottom > b.top) cv_->fillRect(b, withA(brick, a));
    }
  }
}

// Themed Dark: behind the title, the game's pattern (Super Mario Bros.' bricks,
// the Lost Levels' in its own tint, SMB2's starry night, SMB3's checkers; a
// starry sky for the collection).
void Menu::drawHeaderArt(RectF r, float a) {
  const float h = r.bottom - r.top;
  cv_->pushClip(r);
  switch (gameArt_) {
    case 1: drawBricks(r, rgb(0xB4432B), rgb(0x5E1E10), h / 4, a); break;
    case 2: drawBricks(r, rgb(0x2E8B57), rgb(0x123D24), h / 4, a); break;
    case 4: {
      cv_->fillRect(r, rgb(0x14100C, a));
      const float c = h / 3;
      for (int row = 0; row < 3; row++)
        for (int col = 0; col * c < r.right - r.left; col++)
          if ((row + col) & 1) cv_->fillRect(rectF(r.left + col * c, r.top + row * c, r.left + (col + 1) * c, r.top + (row + 1) * c),
                                             rgb(0xE07A12, 0.85f * a));
      break;
    }
    default: {  // (night: SMB2's dream, or the collection's sky)
      cv_->fillGradient(r, gameArt_ == 3 ? rgb(0x2A1B5C, a) : rgb(0x10224A, a), gameArt_ == 3 ? rgb(0x5B3A9E, a) : rgb(0x2B4C8C, a));
      uint32_t seed = 7;
      for (int k = 0; k < 28; k++) {
        seed = seed * 1103515245u + 12345u;
        const float sx = r.left + (seed >> 8) % 1000 / 1000.0f * (r.right - r.left);
        seed = seed * 1103515245u + 12345u;
        const float sy = r.top + (seed >> 8) % 1000 / 1000.0f * h;
        const float sr = h * (0.025f + ((seed >> 4) % 3) * 0.012f);
        drawStar(sx, sy, sr, rgb(0xFFF1A8, 0.8f * a), rgb(0xFFF1A8, 0), 0.0f);
      }
      break;
    }
  }
  // (a shade along the bottom, the panel's colour)
  cv_->fillGradient(rectF(r.left, r.bottom - h * 0.35f, r.right, r.bottom), rgb(kPanel, 0), rgb(kPanel, 0.65f * a));
  cv_->popClip();
}

void Menu::text(const std::wstring& s, RectF r, float size, bool bold, ColorF c,
                TextAlign align, ParaAlign palign) {
  text(s, r, size, bold ? kWeightSemiBold : kWeightNormal, c, align, palign);
}

void Menu::text(const std::wstring& s, RectF r, float size, int weight, ColorF c,
                TextAlign align, ParaAlign palign) {
  if (!cv_) return;
  if (style == kRetro && !hasCyrillic(s)) pixelText(s, r, size * 0.78f, c, align, palign);  // (pixels read larger: a little smaller)
  else
    cv_->text(s, r, size, style == kStorybook && weight < kWeightSemiBold ? kWeightSemiBold : weight, c, align, palign);
}

float Menu::measure(const std::wstring& s, float size, bool bold) {
  return measure(s, size, bold ? kWeightSemiBold : kWeightNormal);
}

float Menu::measure(const std::wstring& s, float size, int weight) {
  if (!cv_ || s.empty()) return 0.0f;
  if (style == kRetro && !hasCyrillic(s)) return pixelMeasure(s, size * 0.78f);
  return cv_->measure(s, size, style == kStorybook && weight < kWeightSemiBold ? kWeightSemiBold : weight);
}

void Menu::fillRound(RectF r, float radius, ColorF c) { roundRect(r, radius, c); }

void Menu::outlineRound(RectF r, float radius, float width, ColorF c) {
  if (cv_) cv_->strokeRound(r, radius, width, c);
}

void Menu::roundRect(RectF r, float radius, ColorF c) {
  if (cv_) cv_->fillRound(r, radius, c);
}

void Menu::push(std::shared_ptr<MenuPage> p) {
  if (p->rebuild) p->rebuild(*p);
  if (p->sel >= (int)p->items.size()) p->sel = 0;
  stack_.push_back(p);
  toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(), [](const Toast& t) { return t.hint; }),
                toasts_.end());
  if (!p->items.empty() && !selectable(p->items[p->sel])) moveSel(1);
}

void Menu::pop() {
  if (stack_.empty()) return;
  if (stack_.back()->onLeave) stack_.back()->onLeave();
  stack_.pop_back();
  refresh();
}

void Menu::closeAll() {
  while (!stack_.empty()) pop();
}

void Menu::refresh() {
  MenuPage* p = top();
  if (p && p->rebuild) {
    int sel = p->sel;
    p->rebuild(*p);
    p->sel = std::min(sel, (int)p->items.size() - 1);
    if (p->sel < 0) p->sel = 0;
    if (!p->items.empty() && !selectable(p->items[p->sel])) moveSel(1);
  }
}

void Menu::confirm(const std::string& question, std::function<void()> yes, const std::string& detail) {
  auto p = std::make_shared<MenuPage>();
  p->title = question;
  p->subtitle = detail;
  p->items.push_back(MenuItem::action("Yes", [this, yes]() {
    auto y = yes;  // (popping destroys this item)
    pop();
    y();
  }));
  p->items.push_back(MenuItem::action("No", [this]() { pop(); }));
  p->sel = 1;
  push(p);
}

bool Menu::selectable(const MenuItem& it) const {
  if (it.kind == MenuItem::Label || it.kind == MenuItem::Separator) return false;
  if (it.enabled && !it.enabled()) return false;
  return true;
}

void Menu::moveSel(int dir) {
  MenuPage* p = top();
  if (!p || p->items.empty()) return;
  int n = (int)p->items.size();
  int s = p->sel;
  for (int i = 0; i < n; i++) {
    s = (s + dir + n) % n;
    if (selectable(p->items[s])) {
      p->sel = s;
      return;
    }
  }
}

// Callbacks are copied before they run: an action may close the menu or
// rebuild the page, which destroys the item (and the original std::function).
void Menu::activate(MenuItem& it) {
  if (it.onActivate) {  // an explicit action wins (e.g. play the chosen number)
    auto f = it.onActivate;
    f();
    return;
  }
  switch (it.kind) {
    case MenuItem::Toggle:
      if (it.set) {
        auto set = it.set;
        set(it.get() ? 0 : 1);
      }
      break;
    case MenuItem::Choice:
      adjust(it, 1);
      break;
    default: break;
  }
}

void Menu::adjust(MenuItem& it, int dir) {
  if (!it.get || !it.set) return;
  auto set = it.set;  // see activate()
  int v = it.get();
  if (it.kind == MenuItem::Toggle) {
    set(v ? 0 : 1);
  } else if (it.kind == MenuItem::Choice) {
    int n = (int)it.options().size();
    if (n <= 0) return;
    v += dir;
    if (it.wrap) v = (v + n) % n;
    else v = std::clamp(v, 0, n - 1);
    set(v);
  } else if (it.kind == MenuItem::Slider) {
    set(std::clamp(v + dir * it.step, it.minV, it.maxV));
  }
}

void Menu::tickToasts(float dt) {
  time_ += dt;
  for (auto& t : toasts_) t.time -= dt;
  toasts_.erase(std::remove_if(toasts_.begin(), toasts_.end(), [](const Toast& t) { return t.time <= 0; }),
                toasts_.end());
  if (!banners_.empty()) {
    banners_.front().t += dt;
    if (banners_.front().t > 0.35f + 4.0f + 0.5f) banners_.erase(banners_.begin());
  }
}

void Menu::update(const MenuInput& in, float dt) {
  if (stack_.empty() || capturing) return;
  // Keep the page (and the closures its items hold) alive until we return,
  // even if an action closes the menu.
  std::shared_ptr<MenuPage> keep = stack_.back();
  MenuPage* p = keep.get();

  // Auto-repeat for held directions
  int dir = in.up ? -1 : in.down ? 1 : in.left ? -2 : in.right ? 2 : 0;
  bool fire = false;
  if (dir != repeatDir_) {
    repeatDir_ = dir;
    repeatTimer_ = 0.38f;
    fire = dir != 0;
  } else if (dir != 0) {
    repeatTimer_ -= dt;
    if (repeatTimer_ <= 0) {
      repeatTimer_ = 0.07f;
      fire = true;
    }
  }
  MenuInput e;
  if (fire) {
    e.up = dir == -1;
    e.down = dir == 1;
    e.left = dir == -2;
    e.right = dir == 2;
  }
  e.confirm = in.confirm;
  e.back = in.back;
  e.tabLeft = in.tabLeft;
  e.tabRight = in.tabRight;

  if (e.up || e.down) p->freeScroll = false;
  if (p->inputCustom && p->inputCustom(*this, e)) return;
  if (e.back) {
    pop();
    return;
  }
  if (p->items.empty()) return;
  if (e.up) moveSel(-1);
  if (e.down) moveSel(1);
  MenuItem& it = p->items[p->sel];
  if (!selectable(it)) return;
  if (e.left || e.right) {
    adjust(it, e.left ? -1 : 1);
    return;  // the setter may have rebuilt the page; `it` is no longer valid
  }
  if (e.confirm) activate(it);
}

void Menu::notify(const std::string& text, float seconds, bool hint) {
  if (!toasts_.empty() && toasts_.back().text == text) {
    toasts_.back().time = toasts_.back().total = seconds;
    return;
  }
  toasts_.push_back({text, seconds, seconds, hint});
  if (toasts_.size() > 4) toasts_.erase(toasts_.begin());
}

void Menu::achievement(const std::string& name, const std::string& desc) { banners_.push_back({name, desc, 0.0f}); }

// In play: top right, below SMB1's HUD rows (scanlines 16-31, so from about
// 15.5% of the height) and the FPS counter, stacking down. With the menu open
// the top holds titles, so toasts sit bottom centre over the key hints.
void Menu::drawToasts(int w, int h, float s) {
  bool bottom = open();
  float size = bottom ? 19 * s : 24 * s;
  float lh = size * kLine, th = lh * 1.5f;
  float y = bottom ? h - th - h * 0.012f : std::max(64 * s, h * 0.155f);
  for (size_t i = 0; i < toasts_.size(); i++) {
    const Toast& t = toasts_[bottom ? toasts_.size() - 1 - i : i];  // newest nearest the edge
    float a = std::min(1.0f, t.time * 3.0f) * std::min(1.0f, (t.total - t.time) * 6.0f + 0.2f);
    std::wstring ws = widen(t.text);
    float tw = std::min(measure(ws, size, false), w * 0.8f);
    float bw = tw + h * 0.05f;
    RectF r = bottom ? rectF((w - bw) * 0.5f, y, (w + bw) * 0.5f, y + th)
                           : rectF(w - bw - 16 * s, y, w - 16 * s, y + th);
    const Look& L = kLooks[style];
    const float rr = style == kRetro ? 0.0f : th * 0.3f;
    roundRect(r, rr, rgb(L.toastBg, 0.94f * a));
    if (style == kStorybook) outlineRound(r, rr, std::max(2.0f, h / 360.0f), rgb(kInk, a));
    if (style == kRetro) cv_->strokeRect(r, std::max(2.0f, h / 360.0f), rgb(L.toastText, a));
    roundRect(rectF(r.left, r.top + th * 0.2f, r.left + std::max(3.0f, h / 300.0f), r.top + th * 0.8f), 2.0f,
              withA(accent_, a));
    text(ws, rectF(r.left + h * 0.025f, r.top, r.right - h * 0.02f, r.bottom), size, false, rgb(L.toastText, a));
    y += bottom ? -th * 1.15f : th * 1.15f;
  }
}

// "Achievement unlocked": a small card (a star, the name and what it was for)
// slides down at the top, stays a few seconds and fades.
void Menu::drawBanner(int w, int h, float s) {
  if (banners_.empty()) return;
  const Banner& b = banners_.front();
  const float kIn = 0.35f, kStay = 4.0f;
  float a = b.t < kIn ? b.t / kIn : b.t > kIn + kStay ? std::max(0.0f, 1.0f - (b.t - kIn - kStay) / 0.5f) : 1.0f;
  float slide = b.t < kIn ? 1.0f - (1.0f - a) * (1.0f - a) : 1.0f;
  const std::wstring head = L"Достижение получено", name = widen(b.name), desc = widen(b.desc);
  float ss = 19 * s, sb = 26 * s;
  float ls = ss * kLine, lb = sb * kLine, pad = ls * 0.55f;
  float textH = ls + lb + (desc.empty() ? 0.0f : ls);
  float icon = textH * 0.78f;
  float maxTw = w * 0.86f - icon - pad * 3;
  float nameS = std::min(1.0f, maxTw / std::max(1.0f, measure(name, sb, true)));
  float descS = std::min(1.0f, maxTw / std::max(1.0f, measure(desc, ss, false)));
  float tw = std::max({measure(head, ss, false), measure(name, sb, true) * nameS, measure(desc, ss, false) * descS});
  float bw = icon + tw + pad * 3, bh = textH + pad * 1.6f;
  RectF r = rectF((w - bw) * 0.5f, h * 0.025f - (1 - slide) * (bh + h * 0.025f), 0, 0);
  r.right = r.left + bw;
  r.bottom = r.top + bh;
  const bool story = style == kStorybook, retro = style == kRetro;
  roundRect(r, retro ? 0.0f : bh * 0.2f, rgb(story ? 0xFFF8E4 : retro ? 0x000000 : 0x141824, 0.95f * a));
  if (retro) cv_->strokeRect(r, std::max(2.0f, h / 300.0f), rgb(kRetroGold, a));
  else outlineRound(r, bh * 0.2f, std::max(story ? 3.0f : 1.5f, h / (story ? 300.0f : 480.0f)), rgb(story ? kInk : kGold, a));
  RectF ic = rectF(r.left + pad * 1.1f, r.top + (bh - icon) * 0.5f, 0, 0);
  ic.right = ic.left + icon;
  ic.bottom = ic.top + icon;
  roundRect(ic, icon * 0.5f, rgb(0x2B2617, a));
  cv_->strokeEllipse((ic.left + ic.right) * 0.5f, (ic.top + ic.bottom) * 0.5f, icon * 0.5f, icon * 0.5f,
                     std::max(1.5f, h / 540.0f), rgb(kGold, a));
  drawStar((ic.left + ic.right) * 0.5f, (ic.top + ic.bottom) * 0.5f, icon * 0.34f, rgb(0xFFD83D, a),
           rgb(0xB8860B, a), std::max(1.0f, h / 900.0f));
  float tx = ic.right + pad, y = r.top + pad * 0.8f;
  text(head, rectF(tx, y, r.right, y + ls), ss, false, rgb(story ? 0xB8860B : kGold, a), kAlignLeading,
       kParaNear);
  y += ls;
  text(name, rectF(tx, y, r.right, y + lb), sb * nameS, true, rgb(story ? kInk : 0xFFFFFF, a), kAlignLeading,
       kParaNear);
  y += lb;
  if (!desc.empty())
    text(desc, rectF(tx, y, r.right, y + ls), ss * descS, false, rgb(story ? 0x6B4E32 : kSub, a), kAlignLeading,
         kParaNear);
}

// A five-pointed star (point up) of outer radius r, drawn as a shape so it sits
// exactly in the middle: its box, not its circumcircle, is centred on (cx, cy)
// (the lower points reach only cos 36° = 0.809 r below the centre).
void Menu::drawStar(float cx, float cy, float r, ColorF fill, ColorF edge, float edgeW) {
  const float kPi = 3.14159265f, inner = r * 0.42f, oy = cy + r * (1.0f - 0.809f) * 0.5f;
  PointF pts[10];
  for (int i = 0; i < 10; i++) {
    float ang = -kPi / 2 + i * kPi / 5, rr = i % 2 ? inner : r;
    pts[i] = {cx + rr * std::cos(ang), oy + rr * std::sin(ang)};
  }
  cv_->fillPolygon(pts, 10, fill);
  cv_->strokePolygon(pts, 10, edgeW, edge);
}

void Menu::drawOsd(int w, int h, const std::string& fps, const std::string& status) {
  if (!cv_) return;
  float s = std::max(h / 1080.0f, 0.55f);
  auto card = [&](RectF r, const std::string& t, ColorF c) {
    roundRect(r, (r.bottom - r.top) * 0.3f, rgb(0x181C26, 0.85f));
    text(widen(t), r, 20 * s, true, c, kAlignCenter);
  };
  if (!status.empty()) card(rectF(16 * s, 16 * s, 236 * s, 52 * s), status, rgb(0xFFD866));
  if (!fps.empty()) card(rectF(w - 196 * s, 16 * s, w - 16 * s, 52 * s), fps, rgb(0x9BE59B));
  drawToasts(w, h, s);
  drawBanner(w, h, s);
}

void Menu::draw(int w, int h, float anim) {
  MenuPage* p = top();
  if (!p || !cv_) return;
  scale_ = std::max(h / 1080.0f, 0.55f);
  const float s = scale_, W = (float)w, H = (float)h;
  const float a = std::clamp(anim, 0.0f, 1.0f);
  const Look& L = kLooks[std::clamp(style, 0, kStyleCount - 1)];
  const bool story = style == kStorybook, retro = style == kRetro, themed = style == kThemedDark;
  const float sizeTitle = (story ? 56 : retro ? 44 : themed ? 54 : 48) * s, sizeBody = 26 * s, sizeSmall = 19 * s;
  const float lhTitle = sizeTitle * kLine, lhBody = sizeBody * kLine, lhSmall = sizeSmall * kLine;
  const float ink = std::max(2.0f, H / 300.0f);  // (Storybook's outline width)

  // Dim the game
  if (story) cv_->fillRect(rectF(0, 0, W, H), colorF(0.10f, 0.22f, 0.50f, 0.55f * a));  // (a sky-blue wash)
  else cv_->fillRect(rectF(0, 0, W, H), colorF(0.02f, 0.027f, 0.047f, (retro ? 0.8f : 0.6f) * a));

  // The panel
  const bool wide = p->wide || p->listFraction < 0.999f;
  float pw = std::min({W * (wide ? 0.8f : 0.62f), H * (wide ? 1.5f : 1.15f), W - 32 * s});
  float ph = H * 0.84f;
  RectF panel = rectF((W - pw) * 0.5f, (H - ph) * 0.5f + (1 - a) * 24 * s, 0, 0);
  panel.right = panel.left + pw;
  panel.bottom = panel.top + ph;
  const float rad = retro ? 0.0f : story ? H * 0.03f : H * 0.018f, pad = H * 0.035f;
  if (story) {
    // a cream card, a thick dark outline and a solid shadow below right
    roundRect(rectF(panel.left + ink * 2.5f, panel.top + ink * 3.5f, panel.right + ink * 2.5f, panel.bottom + ink * 3.5f),
              rad, rgb(kInk, 0.75f * a));
    roundRect(panel, rad, rgb(L.panel, L.panelAlpha * a));
    outlineRound(panel, rad, ink * 1.6f, rgb(kInk, a));
  } else if (retro) {
    cv_->fillRect(panel, rgb(L.panel, L.panelAlpha * a));
  } else {
    roundRect(rectF(panel.left + rad * 0.3f, panel.top + rad * 0.5f, panel.right + rad * 0.3f,
                    panel.bottom + rad * 0.5f),
              rad, rgb(0, 0.5f * a));
    roundRect(panel, rad, rgb(L.panel, L.panelAlpha * a));
    outlineRound(panel, rad, std::max(1.5f, H / 540.0f), withA(mix(accent_, rgb(kPanel), 0.35f), a));
  }

  // Long titles and hints shrink to fit the panel instead of running out of it.
  auto fit = [&](const std::wstring& t, float size, bool bold, float room) {
    return size * std::min(1.0f, room / std::max(1.0f, measure(t, size, bold)));
  };
  const float tx = panel.left + pad, inner = pw - pad * 2;
  float y = panel.top + pad * 0.8f;
  if (retro) {  // brick bars along the top and the bottom
    const float bb = std::max(6.0f, H * 0.022f);
    drawBricks(rectF(panel.left, panel.top, panel.right, panel.top + bb * 2), rgb(kBrick), rgb(0x000000), bb, a);
    drawBricks(rectF(panel.left, panel.bottom - bb * 2, panel.right, panel.bottom), rgb(kBrick), rgb(0x000000), bb, a);
    y += bb * 1.6f;
  }
  float headTop = y;
  if (themed) {  // the game's pattern behind the breadcrumb and the title
    // (a banner inset in the panel, under the breadcrumb and the title)
    const float hb = (stack_.size() > 1 ? lhSmall : 0.0f) + lhTitle + pad * 0.6f, m = pad * 0.3f;
    const RectF band = rectF(panel.left + m, panel.top + m, panel.right - m, panel.top + m + hb);
    drawHeaderArt(band, a);
    cv_->strokeRect(band, std::max(1.0f, H / 720.0f), withA(mix(accent_, rgb(kPanel), 0.35f), a));
    headTop = band.bottom;
  }
  if (stack_.size() > 1) {  // breadcrumb: the pages this one was opened from
    std::wstring crumb;
    for (size_t i = 0; i + 1 < stack_.size(); i++) crumb += widen(stack_[i]->title) + L"  »  ";
    text(crumb, rectF(tx, y, panel.right - pad, y + lhSmall), fit(crumb, sizeSmall, false, inner), false,
         rgb(themed ? 0xE8ECF4 : L.crumb, a));
    y += lhSmall;
  }
  std::wstring title = widen(p->title);
  float titleRoom = inner;
  closeHit_ = RectF{};
  if (touchUi) {
    // (top right: back, or out of the menu)
    const float cs = lhTitle * 0.9f;
    closeHit_ = rectF(panel.right - pad - cs, y + (lhTitle - cs) * 0.5f, panel.right - pad, y + (lhTitle + cs) * 0.5f);
    if (story) {
      roundRect(closeHit_, cs * 0.5f, rgb(0xFFD400, a));
      outlineRound(closeHit_, cs * 0.5f, ink, rgb(kInk, a));
    } else {
      roundRect(closeHit_, retro ? 0.0f : cs * 0.5f, rgb(retro ? 0x3C3C3C : 0x262B38, a));
    }
    text(stack_.size() > 1 ? L"\x2190" : L"\x00D7", closeHit_, sizeBody, true, rgb(story ? kInk : kText, a), kAlignCenter);
    titleRoom -= cs + pad * 0.5f;
  }
  if (style == kClassic) {
    text(title, rectF(tx, y, panel.right - pad, y + lhTitle), fit(title, sizeTitle, true, titleRoom), true,
         withA(accent_, a));
  } else {
    // the title in the display face: Storybook's in the game's colour, outlined;
    // Themed Dark's white over the game's pattern; Retro's gold pixels
    const std::wstring& t = title;
    const float ts = sizeTitle * std::min(1.0f, titleRoom / std::max(1.0f, displayMeasure(t, sizeTitle)));
    if (story)
      displayText(t, rectF(tx, y, panel.right - pad, y + lhTitle), ts, withA(accent_, a),
                  rgb(kInk, a), ink * 1.2f);
    else if (themed)
      displayText(t, rectF(tx, y, panel.right - pad, y + lhTitle), ts, rgb(0xFFFFFF, a), rgb(0x0B0D12, 0.85f * a), ink);
    else
      displayText(t, rectF(tx, y, panel.right - pad, y + lhTitle), ts, rgb(kRetroGold, a), rgb(0, 0), 0.0f);
  }
  y += lhTitle;
  if (themed) y = std::max(y, headTop);
  if (!p->subtitle.empty()) {
    std::wstring sub = widen(p->subtitle);
    text(sub, rectF(tx, y - lhSmall * 0.15f, panel.right - pad, y + lhSmall * 0.85f),
         fit(sub, sizeSmall, false, inner), false, rgb(L.sub, a));
    y += lhSmall;
  }
  y += pad * 0.35f;
  if (story) cv_->fillRect(rectF(tx, y, panel.right - pad, y + std::max(2.0f, H / 400.0f)), rgb(kInk, 0.25f * a));
  else if (!retro && !themed)
    cv_->fillRect(rectF(tx, y, panel.right - pad, y + std::max(1.0f, H / 720.0f)), withA(accent_, 0.35f * a));
  y += pad * 0.45f;

  // The list (beside a custom panel on pages that have one)
  // (the footer: the selected row's description, wrapped onto up to three lines
  // at a readable size rather than shrunk onto one, then the keys)
  const float sizeHelp = 22 * s, lhHelp = sizeHelp * kLine;
  const float row = lhBody * 1.32f, footerH = lhHelp * 3.1f + lhSmall * 1.75f + (retro ? H * 0.04f : 0.0f);
  const float listTop = y, listBottom = panel.bottom - footerH - pad * 0.5f;
  const float listW = inner * p->listFraction;
  const float vx = tx + listW;  // values end here
  const int visible = std::max(1, (int)((listBottom - listTop) / row));
  const int n = (int)p->items.size();
  // Keep the selection in view (smooth scroll); on the last selectable row,
  // also bring the read-only rows after it (e.g. Options' Hotkeys) into view.
  float target = p->scroll;
  if (n > 0 && !p->freeScroll) {
    if (p->sel < target + 1) target = (float)std::max(0, p->sel - 1);
    if (p->sel > target + visible - 2) target = (float)(p->sel - visible + 2);
    int last = -1;
    for (int i = n - 1; i >= 0 && last < 0; i--)
      if (selectable(p->items[i])) last = i;
    if (p->sel == last) target = std::max(target, std::min((float)p->sel, (float)(n - visible)));
  }
  target = std::clamp(target, 0.0f, (float)std::max(0, n - visible));
  p->scroll += (target - p->scroll) * 0.35f;
  if (std::fabs(target - p->scroll) < 0.01f) p->scroll = target;

  cv_->pushClip(rectF(panel.left, listTop - row * 0.1f, panel.right, listBottom + row * 0.1f));
  rowHits_.clear();
  rowH_ = row;
  int first = (int)std::floor(p->scroll);
  for (int i = first; i < n && i < first + visible + 1; i++) {
    float ry = listTop + (i - p->scroll) * row;
    if (ry < listTop - row * 0.5f || ry + row > listBottom + row * 0.5f) continue;
    MenuItem& it = p->items[i];
    if (ry + row * 0.5f >= listTop && ry + row * 0.5f <= listBottom)
      rowHits_.push_back({rectF(panel.left + pad * 0.5f, ry, vx + pad * 0.5f, ry + row), i});
    const bool en = !it.enabled || it.enabled();
    const bool sel = i == p->sel && selectable(it);
    if (it.kind == MenuItem::Separator) {
      if (!it.label.empty()) {
        const RectF hr = rectF(tx, ry + row - lhSmall * 1.25f, vx, ry + row - lhSmall * 0.05f);
        if (story) displayText(widen(it.label), hr, sizeSmall * 1.25f, withA(accent_, a), rgb(0, 0), 0.0f);
        else if (retro) text(widen(it.label), hr, sizeSmall, true, rgb(kRetroGold, a));
        else text(widen(it.label), hr, sizeSmall, true, withA(accent_, 0.9f * a));
      }
      continue;
    }
    // the selection: Storybook's yellow pill (outlined) with a star; Retro's
    // gold arrow; Themed Dark's tinted bar with a star; Classic's tinted bar
    float cursor = 0;  // (room the cursor takes before the label)
    if (sel) {
      const RectF hr = rectF(panel.left + pad * 0.5f, ry + row * 0.06f, vx + pad * 0.5f, ry + row * 0.94f);
      const float bh = hr.bottom - hr.top;
      if (story) {
        roundRect(hr, bh * 0.5f, rgb(0xFFD400, a));
        outlineRound(hr, bh * 0.5f, ink, rgb(kInk, a));
        const float bob = std::sin(time_ * 5.0f) * bh * 0.04f;
        drawStar(hr.left + bh * 0.55f, (hr.top + hr.bottom) * 0.5f + bob, bh * 0.3f, rgb(0xFFFFFF, a), rgb(kInk, a),
                 ink * 0.7f);
        cursor = bh * 0.75f;
      } else if (retro) {
        const float cs = sizeBody * 0.45f, cx = tx + std::sin(time_ * 6.0f) * cs * 0.12f, cy = ry + row * 0.5f;
        const PointF tri[3] = {{cx, cy - cs * 0.7f}, {cx + cs, cy}, {cx, cy + cs * 0.7f}};
        cv_->fillPolygon(tri, 3, rgb(kRetroGold, a));
        cursor = cs * 1.8f;
      } else {
        float pulse = 0.22f + 0.06f * std::sin(time_ * 4.0f);
        roundRect(hr, row * 0.2f, withA(accent_, pulse * a));
        if (themed) {
          drawStar(hr.left + bh * 0.5f, (hr.top + hr.bottom) * 0.5f, bh * 0.26f, rgb(0xFFD83D, a), rgb(0xB8860B, a),
                   std::max(1.0f, H / 900.0f));
          cursor = bh * 0.6f;
        } else {
          roundRect(rectF(hr.left, hr.top + bh * 0.18f, hr.left + std::max(3.0f, H / 300.0f), hr.top + bh * 0.82f),
                    2.0f, withA(accent_, a));
        }
      }
    }
    ColorF col = rgb(!en ? L.dim : sel ? L.rowSel : L.text, a);
    ColorF vcol = rgb(!en ? L.dim : sel ? L.rowSel : L.value, a);
    const float lx = tx + (sel ? std::max(cursor, story || retro || themed ? 0.0f : pad * 0.35f) : retro ? sizeBody * 0.81f : 0);
    const RectF rr = rectF(lx, ry, vx, ry + row);
    std::wstring label = widen(it.label);
    // the value on the right, and what the label may use
    std::wstring val;
    float valRoom = 0;  // space the value's control takes
    switch (it.kind) {
      case MenuItem::Toggle: {
        bool on = it.get && it.get();
        float sh = lhBody * 0.62f, sw = sh * 1.9f;
        RectF sr = rectF(vx - sw, ry + (row - sh) * 0.5f, vx, ry + (row + sh) * 0.5f);
        if (retro) {
          // a ? block when on, a used block when off
          const float bs = sh * 1.15f;
          RectF b = rectF(vx - bs, ry + (row - bs) * 0.5f, vx, ry + (row + bs) * 0.5f);
          cv_->fillRect(b, rgb(on ? kRetroGold : 0x7A3C10, (en ? 1.0f : 0.4f) * a));
          cv_->strokeRect(b, std::max(2.0f, bs * 0.08f), rgb(on ? kBrick : 0x3A1A08, a));
          if (on) pixelText(L"?", b, bs * 0.75f, rgb(kBrick, a), kAlignCenter, kParaCenter);
          sw = bs;
        } else {
          const bool lit = on;
          const ColorF track = lit ? (story ? rgb(0x43B047, (en ? 1.0f : 0.4f) * a) : withA(accent_, (en ? 1.0f : 0.4f) * a))
                                   : rgb(L.off, a);
          roundRect(sr, sh * 0.5f, track);
          if (story) outlineRound(sr, sh * 0.5f, ink * 0.8f, rgb(kInk, a));
          float kx = on ? sr.right - sh : sr.left;
          const RectF knob = rectF(kx + sh * 0.12f, sr.top + sh * 0.12f, kx + sh * 0.88f, sr.top + sh * 0.88f);
          roundRect(knob, sh * 0.38f, rgb(L.knob, a));
          if (story) outlineRound(knob, sh * 0.38f, ink * 0.6f, rgb(kInk, a));
        }
        valRoom = sw + sh * 0.7f;
        if (it.valueText) {  // a note beside the switch (what the setting needs, ...)
          std::wstring note = widen(it.valueText());
          float right = vx - sw - sh * 0.7f, left = lx + measure(label, sizeBody, sel) + sh;
          float room = std::max(0.0f, right - left);
          float w0 = measure(note, sizeBody, false);
          if (!note.empty() && room > w0 * 0.35f)
            text(note, rectF(left, ry, right, ry + row), sizeBody * std::min(1.0f, room / std::max(1.0f, w0)), false,
                 vcol, kAlignTrailing);
          valRoom = std::max(valRoom, vx - left);
        }
        break;
      }
      case MenuItem::Choice: {
        if (it.valueText) val = widen(it.valueText());
        else if (it.get && it.options) {
          auto o = it.options();
          int v = it.get();
          val = widen((v >= 0 && v < (int)o.size()) ? o[v] : "?");
        }
        if (sel) val = L"◀  " + val + L"  ▶";
        break;
      }
      case MenuItem::Slider: {
        int c = it.get ? it.get() : 0;
        std::wstring txt = it.valueText ? widen(it.valueText()) : std::to_wstring(c) + widen(it.suffix);
        float bw = pw * 0.22f, bh = std::max(3.0f, H / 200.0f);
        float numW = measure(L"000 ms", sizeBody, false) + pad * 0.45f;  // (the value, clear of the knob)
        float f = it.maxV > it.minV ? (float)(c - it.minV) / (it.maxV - it.minV) : 0;
        f = std::clamp(f, 0.0f, 1.0f);
        if (retro) {
          // ten blocks, lit up to the value
          const float gap = bh, cell = (bw - gap * 9) / 10, ch = cell * 0.9f;
          const int lit = (int)std::lround(f * 10);
          for (int k = 0; k < 10; k++) {
            const float bx = vx - numW - bw + k * (cell + gap);
            cv_->fillRect(rectF(bx, ry + (row - ch) * 0.5f, bx + cell, ry + (row + ch) * 0.5f),
                          rgb(k < lit ? (en ? kRetroGold : 0x7C7C7C) : 0x3C3C3C, a));
          }
        } else {
          const float th = story ? bh * 2.2f : bh;
          RectF br = rectF(vx - bw - numW, ry + row * 0.5f - th * 0.5f, vx - numW, ry + row * 0.5f + th * 0.5f);
          roundRect(br, th * 0.5f, rgb(L.off, a));
          roundRect(rectF(br.left, br.top, br.left + bw * f, br.bottom), th * 0.5f,
                    en ? withA(accent_, a) : rgb(L.dim, a));
          if (story) outlineRound(br, th * 0.5f, ink * 0.7f, rgb(kInk, a));
          float kx = br.left + bw * f;
          const float kr = story ? th * 0.95f : bh * 1.4f;
          const RectF knob = rectF(kx - kr, ry + row * 0.5f - kr, kx + kr, ry + row * 0.5f + kr);
          roundRect(knob, kr, rgb(L.knob, a));
          if (story) outlineRound(knob, kr, ink * 0.7f, rgb(kInk, a));
        }
        text(txt, rr, sizeBody, false, vcol, kAlignTrailing);
        valRoom = bw + numW + bh * 2;
        break;
      }
      case MenuItem::Bind:
        if (capturing && sel) {
          val = L"Нажмите…";
          vcol = retro ? rgb(kRetroGold, a) : story ? rgb(0xC0281E, a) : withA(accent_, a);
        } else if (it.valueText) {
          val = widen(it.valueText());
        }
        break;
      default:
        if (it.valueText) val = widen(it.valueText());
        break;
    }
    if (retro && sel) col = vcol = rgb(kRetroGold, a);
    float labelRoom = vx - lx - valRoom - (val.empty() ? 0.0f : measure(val, sizeBody, false) + pad * 0.5f);
    float labelSize = fit(label, sizeBody, sel, std::max(labelRoom, (vx - lx) * 0.3f));
    text(label, rectF(lx, ry, vx, ry + row), labelSize, sel, col);
    if (!val.empty()) {
      float room = std::max(vx - lx - measure(label, labelSize, sel) - pad * 0.5f, (vx - lx) * 0.25f);
      text(val, rr, fit(val, sizeBody, false, room), false, vcol, kAlignTrailing);
    }
  }
  cv_->popClip();

  // scroll indicators
  if (p->scroll > 0.05f)
    text(L"↑", rectF(tx, listTop - lhSmall * 1.05f, tx + listW, listTop), sizeSmall, false, rgb(L.crumb, a),
         kAlignCenter);
  if (p->scroll + visible < n - 0.05f)
    text(L"↓", rectF(tx, listBottom - lhSmall * 0.3f, tx + listW, listBottom + lhSmall * 0.7f), sizeSmall,
         false, rgb(L.crumb, a), kAlignCenter);

  if (p->drawCustom) {
    RectF cr = p->listFraction < 0.999f ? rectF(vx + pad, listTop, panel.right - pad, listBottom)
                                              : rectF(tx, listTop, panel.right - pad, listBottom);
    p->drawCustom(*this, cv_, cr);
  }

  // Footer: what the selected row does, and the keys
  float fy = panel.bottom - footerH;
  if (story) cv_->fillRect(rectF(tx, fy, panel.right - pad, fy + std::max(2.0f, H / 400.0f)), rgb(kInk, 0.25f * a));
  else if (!retro)
    cv_->fillRect(rectF(tx, fy, panel.right - pad, fy + std::max(1.0f, H / 720.0f)), colorF(1, 1, 1, 0.19f * a));
  std::wstring help;
  if (capturing) help = widen(captureText);
  else if (n > 0 && p->sel < n && selectable(p->items[p->sel])) help = widen(p->items[p->sel].help);
  if (!help.empty()) {
    // words onto lines no wider than the panel; a fourth line's worth goes on the third, shrunk to fit
    std::vector<std::wstring> lines(1);
    size_t at = 0;
    while (at < help.size()) {
      size_t sp = help.find(L' ', at);
      std::wstring word = help.substr(at, sp == std::wstring::npos ? std::wstring::npos : sp - at);
      at = sp == std::wstring::npos ? help.size() : sp + 1;
      if (word.empty()) continue;
      std::wstring tryLine = lines.back().empty() ? word : lines.back() + L" " + word;
      if (lines.size() < 3 && !lines.back().empty() && measure(tryLine, sizeHelp, false) > inner) lines.push_back(word);
      else lines.back() = tryLine;
    }
    const ColorF hc = capturing ? (retro ? rgb(kRetroGold, a) : withA(accent_, a)) : rgb(L.hint, a);
    float ly = fy + lhHelp * 0.2f;
    for (const std::wstring& l : lines) {
      text(l, rectF(tx, ly, panel.right - pad, ly + lhHelp), fit(l, sizeHelp, false, inner), false, hc);
      ly += lhHelp * 0.95f;
    }
  }
  std::wstring keys = !keysHint.empty() ? keysHint
                     : confirmRight     ? L"↑↓ Выбор   ←→ Изменить   Enter / Ⓑ ОК   Esc / Ⓐ Назад"
                                        : L"↑↓ Выбор   ←→ Изменить   Enter / Ⓐ ОК   Esc / Ⓑ Назад";
  const float ky = panel.bottom - lhSmall * 1.45f - (retro ? H * 0.04f : 0.0f);
  text(keys, rectF(tx, ky, panel.right - pad, ky + lhSmall), fit(keys, sizeSmall, false, inner), false, rgb(L.keys, a));
}

#ifdef SMAS_XENON
// (the file select's and the loading card's look: draw()'s panel, title and selection, for screens of their own)
Menu::Skin Menu::skin() const {
  const Look& L = kLooks[std::clamp(style, 0, kStyleCount - 1)];
  Skin k;
  k.story = style == kStorybook;
  k.retro = style == kRetro;
  k.themed = style == kThemedDark;
  k.text = rgb(L.text);
  k.sub = rgb(L.sub);
  k.dim = rgb(L.dim);
  k.keys = rgb(L.keys);
  k.rowSel = rgb(L.rowSel);
  k.tab = k.story ? rgb(kInk) : k.retro ? rgb(kRetroGold) : accent_;
  k.edge = k.story ? rgb(kInk) : k.retro ? rgb(kRetroGold) : mix(accent_, rgb(kPanel), 0.35f);
  return k;
}

RectF Menu::drawFrame(int w, int h, RectF panel, const std::wstring& title, float a, bool wash) {
  if (!cv_) return panel;
  scale_ = std::max(h / 1080.0f, 0.55f);
  skinH_ = (float)h;
  const float s = scale_, W = (float)w, H = (float)h;
  const Look& L = kLooks[std::clamp(style, 0, kStyleCount - 1)];
  const bool story = style == kStorybook, retro = style == kRetro, themed = style == kThemedDark;
  const float sizeTitle = (story ? 56 : retro ? 44 : themed ? 54 : 48) * s, lhTitle = sizeTitle * kLine;
  const float ink = std::max(2.0f, H / 300.0f);
  if (wash) {
    if (story) cv_->fillRect(rectF(0, 0, W, H), colorF(0.10f, 0.22f, 0.50f, 0.55f * a));
    else cv_->fillRect(rectF(0, 0, W, H), colorF(0.02f, 0.027f, 0.047f, (retro ? 0.8f : 0.6f) * a));
  }
  const float rad = retro ? 0.0f : story ? H * 0.03f : H * 0.018f, pad = H * 0.035f;
  if (story) {
    roundRect(rectF(panel.left + ink * 2.5f, panel.top + ink * 3.5f, panel.right + ink * 2.5f, panel.bottom + ink * 3.5f),
              rad, rgb(kInk, 0.75f * a));
    roundRect(panel, rad, rgb(L.panel, L.panelAlpha * a));
    outlineRound(panel, rad, ink * 1.6f, rgb(kInk, a));
  } else if (retro) {
    cv_->fillRect(panel, rgb(L.panel, L.panelAlpha * a));
  } else {
    roundRect(rectF(panel.left + rad * 0.3f, panel.top + rad * 0.5f, panel.right + rad * 0.3f, panel.bottom + rad * 0.5f),
              rad, rgb(0, 0.5f * a));
    roundRect(panel, rad, rgb(L.panel, L.panelAlpha * a));
    outlineRound(panel, rad, std::max(1.5f, H / 540.0f), withA(mix(accent_, rgb(kPanel), 0.35f), a));
  }
  const float tx = panel.left + pad, room = panel.right - panel.left - pad * 2;
  float y = panel.top + pad * 0.8f, bottom = panel.bottom - pad;
  if (retro) {
    const float bb = std::max(6.0f, H * 0.022f);
    drawBricks(rectF(panel.left, panel.top, panel.right, panel.top + bb * 2), rgb(kBrick), rgb(0x000000), bb, a);
    drawBricks(rectF(panel.left, panel.bottom - bb * 2, panel.right, panel.bottom), rgb(kBrick), rgb(0x000000), bb, a);
    y += bb * 1.6f;
    bottom -= bb * 1.6f;
  }
  float headBottom = y + lhTitle;
  if (themed) {
    const float m = pad * 0.3f;
    const RectF band = rectF(panel.left + m, panel.top + m, panel.right - m, panel.top + m + lhTitle + pad * 0.6f);
    drawHeaderArt(band, a);
    cv_->strokeRect(band, std::max(1.0f, H / 720.0f), withA(mix(accent_, rgb(kPanel), 0.35f), a));
    headBottom = std::max(headBottom, band.bottom);
  }
  if (!title.empty()) {
    if (style == kClassic) {
      const float ts = sizeTitle * std::min(1.0f, room / std::max(1.0f, measure(title, sizeTitle, true)));
      text(title, rectF(tx, y, panel.right - pad, y + lhTitle), ts, true, withA(accent_, a));
    } else {
      const float ts = sizeTitle * std::min(1.0f, room / std::max(1.0f, displayMeasure(title, sizeTitle)));
      const RectF tr = rectF(tx, y, panel.right - pad, y + lhTitle);
      if (story) displayText(title, tr, ts, withA(accent_, a), rgb(kInk, a), ink * 1.2f);
      else if (themed) displayText(title, tr, ts, rgb(0xFFFFFF, a), rgb(0x0B0D12, 0.85f * a), ink);
      else displayText(title, tr, ts, rgb(kRetroGold, a), rgb(0, 0), 0.0f);
    }
  }
  y = headBottom + pad * 0.35f;
  if (story) cv_->fillRect(rectF(tx, y, panel.right - pad, y + std::max(2.0f, H / 400.0f)), rgb(kInk, 0.25f * a));
  else if (!retro && !themed)
    cv_->fillRect(rectF(tx, y, panel.right - pad, y + std::max(1.0f, H / 720.0f)), withA(accent_, 0.35f * a));
  y += pad * 0.6f;
  return rectF(tx, y, panel.right - pad, bottom);
}

void Menu::drawBox(RectF r, bool sel, float a, float radius) {
  if (!cv_) return;
  const float line = std::max(2.0f, skinH_ / 300.0f);
  if (style == kStorybook) {
    roundRect(r, radius, sel ? rgb(0xFFD400, a) : rgb(0xF1E2C0, a));
    outlineRound(r, radius, sel ? line : line * 0.6f, rgb(kInk, (sel ? 1.0f : 0.45f) * a));
  } else if (style == kRetro) {
    cv_->fillRect(r, rgb(sel ? 0x1C1C1C : 0x0C0C0C, a));
    cv_->strokeRect(r, sel ? line * 1.2f : line * 0.6f, rgb(sel ? kRetroGold : 0x3C3C3C, a));
  } else {
    const float pulse = 0.22f + 0.06f * std::sin(time_ * 4.0f);
    roundRect(r, radius, sel ? withA(accent_, pulse * a) : colorF(1, 1, 1, 0.05f * a));
    if (sel) outlineRound(r, radius, std::max(1.5f, line * 0.8f), withA(accent_, a));
    else outlineRound(r, radius, 1.0f, colorF(1, 1, 1, 0.08f * a));
  }
}

void Menu::drawRule(float x0, float x1, float y, float a) {
  if (!cv_) return;
  const float H = skinH_;
  if (style == kStorybook) cv_->fillRect(rectF(x0, y, x1, y + std::max(2.0f, H / 400.0f)), rgb(kInk, 0.25f * a));
  else if (style == kRetro) cv_->fillRect(rectF(x0, y, x1, y + std::max(2.0f, H / 360.0f)), rgb(0x3C3C3C, a));
  else cv_->fillRect(rectF(x0, y, x1, y + std::max(1.0f, H / 720.0f)), colorF(1, 1, 1, 0.19f * a));
}
#endif

// A tap: the close button backs out; a row is chosen and used (a slider
// moves the way of the half tapped).
void Menu::tap(float x, float y) {
  if (stack_.empty() || capturing) return;
  std::shared_ptr<MenuPage> keep = stack_.back();
  MenuPage* p = keep.get();
  auto in = [&](const RectF& r) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; };
  if (closeHit_.right > closeHit_.left && in(closeHit_)) {
    pop();
    return;
  }
  for (const RowHit& h : rowHits_) {
    if (!in(h.r) || h.index >= (int)p->items.size()) continue;
    MenuItem& it = p->items[h.index];
    if (!selectable(it)) return;
    p->sel = h.index;
    if (it.kind == MenuItem::Slider) adjust(it, x < (h.r.left + h.r.right) * 0.5f ? -1 : 1);
    else if (it.kind == MenuItem::Choice && !it.onActivate && x < h.r.left + (h.r.right - h.r.left) * 0.5f)
      adjust(it, -1);
    else activate(it);
    return;
  }
}

void Menu::drag(float dy) {
  MenuPage* p = top();
  if (!p || dy == 0) return;
  p->freeScroll = true;
  p->scroll = std::max(0.0f, std::min(p->scroll - dy / std::max(rowH_, 1.0f), (float)std::max(0, (int)p->items.size() - 1)));
}
