Давай начнём с самого начала. Представь, что я твой технический ментор, а мы вместе разрабатываем этот проект. Я буду объяснять тебе архитектуру, алгоритмы и причины конкретных решений по мере разработки.

Я проверил твоё окружение. Всё необходимое для начала уже установлено.

- ✅ Python 3.14.4
- ✅ pytest 9.2.0
- ✅ Hypothesis 6.177.3
- ✅ Virtual environment
- ✅ Git repository

## 1. Что мы вообще собираемся программировать?

Весь проект можно разделить на четыре уровня.

```mermaid
flowchart BT
    A["1. Simulation Engine<br/>Время и обработка событий"]
    B["2. Hardware Model<br/>Камера, лазер, атомы, контроллер"]
    C["3. Fault Injection<br/>Задержки и аппаратные сбои"]
    D["4. Bug Finder<br/>Поиск и воспроизведение ошибок"]

    A --> B
    B --> C
    C --> D
```

Будем строить снизу вверх. Каждый уровень будем отдельно запускать и тестировать.

## 2. План разработки

### Этап 0. Подготовка проекта — 15 минут

- [ ] Заполнить `AGENTS.md` инструкциями для Codex.
- [ ] Заполнить `PROJECT.md` техническим планом.
- [ ] Создать `.gitignore`.
- [ ] Создать `pyproject.toml`.
- [ ] Подготовить структуру Python-пакета.
- [ ] Сделать первый локальный коммит.

### Этап 1. Simulation Engine — 60 минут

Это фундамент всего проекта.

- [ ] Разобраться с discrete-event simulation.
- [ ] Определить представление события `Event`.
- [ ] Реализовать виртуальное время.
- [ ] Реализовать очередь событий через Min-Heap.
- [ ] Реализовать `schedule()` и `run()`.
- [ ] Написать unit-тесты.

**Результат:** программа, которая умеет выполнять произвольные события в правильном хронологическом порядке.

### Этап 2. Hardware Simulation — 60 минут

- [ ] `AtomArray` — хранение и перемещение атомов.
- [ ] `Camera` — создание неизменяемых снимков.
- [ ] `Controller` — получение и обработка снимков.
- [ ] `Laser` — выполнение команд.
- [ ] Собрать первый работающий эксперимент.

**Результат:** виртуальная установка, работающая в идеальных условиях.

### Этап 3. Fault Injection — 40 минут

- [ ] Добавить задержки передачи сообщений.
- [ ] Реализовать генерацию задержек с помощью seed.
- [ ] Смоделировать доставку сообщений в неправильном порядке.
- [ ] Реализовать проверку корректности цели лазера.

**Результат:** возможность провоцировать ошибки в работе контроллера.

### Этап 4. Bug Finder — 60 минут

- [ ] Автоматизировать запуск экспериментов.
- [ ] Реализовать randomized exploration.
- [ ] Реализовать полный перебор небольшого диапазона задержек.
- [ ] Регистрировать нарушения инвариантов.

**Результат:** программа самостоятельно находит последовательности событий, приводящие к ошибке.

### Этап 5. Deterministic Replay — 45 минут

- [ ] Записывать историю событий.
- [ ] Сохранять параметры эксперимента в JSON.
- [ ] Реализовать воспроизведение ошибки.
- [ ] Проверить идентичность повторных запусков.

### Этап 6. Исправление и анализ — 45 минут

- [ ] Исправить контроллер.
- [ ] Повторить эксперименты с теми же входными данными.
- [ ] Сравнить результаты.
- [ ] Добавить property-based testing через Hypothesis.

### Этап 7. Оформление проекта

- [ ] CLI.
- [ ] README на английском.
- [ ] Архитектурная диаграмма.
- [ ] GitHub Actions.
- [ ] Результаты экспериментов.
- [ ] Подготовка к возможным вопросам на интервью.

Первые семь этапов, включая нулевой, занимают по предварительной оценке около 5,5 часов. Оформление и дополнительное изучение теории могут потребовать ещё одного вечера.

---

## 3. Как будет выглядеть структура проекта

К концу разработки мы придём примерно к такой структуре.

```text
quantum_computing/
├── qcontrol/
│   ├── __init__.py
│   ├── __main__.py
│   ├── engine.py
│   ├── events.py
│   ├── devices.py
│   ├── controller.py
│   ├── faults.py
│   ├── explorer.py
│   ├── invariants.py
│   └── replay.py
│
├── tests/
│   ├── test_engine.py
│   ├── test_devices.py
│   ├── test_controller.py
│   └── test_replay.py
│
├── examples/
├── .github/
├── .gitignore
├── pyproject.toml
├── AGENTS.md
├── PROJECT.md
└── README.md
```

Файлы будем создавать по мере необходимости.

---

## 4. Как технически начать прямо сейчас?

Сосредоточимся на первом алгоритме.

Представь, что у тебя есть четыре события, которые ты добавляешь в программу в произвольном порядке.

```python
engine.schedule(30, "Receive frame")
engine.schedule(10, "Move atom")
engine.schedule(0, "Capture frame")
engine.schedule(35, "Activate laser")

engine.run()
```

Мы хотим получить следующий вывод:

```text
[ 0 us] Capture frame
[10 us] Move atom
[30 us] Receive frame
[35 us] Activate laser
```

Причём программа должна выполнить всё практически мгновенно.

Для этого нам нужны всего три вещи.

| Компонент | Представление |
|---|---|
| Event | Объект с временем и информацией о событии |
| Virtual Clock | Обычная целочисленная переменная |
| Event Queue | Min-Heap |

Основной алгоритм на псевдокоде будет выглядеть так:

```python
while queue is not empty:
    event = queue.extract_min()
    current_time = event.time
    execute(event)
```

Во время `execute(event)` могут создаваться новые события, которые тоже попадают в очередь.

Здесь тебе уже пригодятся знания из Advanced Algorithms.

- Вставка события — \(O(\log n)\).
- Извлечение ближайшего события — \(O(\log n)\).
- Просмотр ближайшего события — \(O(1)\).

Где \(n\) — количество событий в очереди.

Именно из этого небольшого алгоритма постепенно вырастет весь наш симулятор.

---

## 5. Как предлагаю распределить работу между нами

| Задача | Кто занимается |
|---|---|
| Настройка окружения и конфигурация | Я |
| Объяснение теории | Я |
| Проектирование архитектуры | Вместе |
| Ключевые алгоритмы | Вместе |
| Рутинный код | Я |
| Тестирование | Вместе |
| Анализ результатов | Вместе |
| Документация и CI | Я |
| Подготовка к интервью | Вместе |

Я хочу, чтобы ты мог в итоге открыть проект на собеседовании и уверенно объяснить, почему он устроен именно так.

**Наша ближайшая цель — этапы 0 и 1.** Подготовить репозиторий и написать собственный детерминированный движок дискретно-событийного моделирования.

На ближайший час можешь вообще забыть про квантовые компьютеры, лазеры, атомы и поиск ошибок. Сейчас перед нами знакомая алгоритмическая задача с приоритетной очередью.







Yes, we absolutely need those. We have two main parts of the project to implement.

## 1. Hardware and control system

| Class | Responsibility | Status |
|---|---|---|
| `AtomArray` | Actual positions of atoms | Almost done |
| `Frame` | Snapshot of the atom array at a particular time | Pending |
| `Camera` | Captures and transmits frames | Pending |
| `Laser` | Executes operations at specified coordinates | Pending |
| `Controller` | Processes frames and issues commands | Pending |

## 2. Simulation infrastructure

| Class | Responsibility |
|---|---|
| `Event` | Represents a scheduled action |
| `SimulationEngine` | Manages virtual time and event execution |
| `FaultInjector` | Introduces artificial delays and failures |
| `BugFinder` | Searches for failing scenarios |
| `EventRecorder` | Records execution history |

## How they interact

```mermaid
flowchart TD
    Controller -->|Command| Laser
    Laser -->|Operation| AtomArray
    AtomArray -->|Current state| Camera
    Camera -->|Frame| Controller

    SimulationEngine -->|Schedules| Camera
    SimulationEngine -->|Schedules| Controller
    SimulationEngine -->|Schedules| Laser
    SimulationEngine -->|Schedules movement| AtomArray

    FaultInjector --> SimulationEngine
```

The interesting architectural detail is that **the Controller has its own perception of reality**.

Imagine the following situation:

```text
Actual AtomArray           Controller's knowledge

.  .  .  .                 .  .  .  .
.  .  .  .                 .  A  .  .
.  .  A  .                 .  .  .  .
.  .  .  .                 .  .  .  .
```

The atom has moved, but the latest camera frame hasn't arrived yet.

The controller believes that atom A is still at `(1, 1)` and commands the laser to fire there.

That's exactly the kind of bug we're trying to discover.

The Controller should therefore obtain its position information exclusively through camera frames. Giving it direct access to `AtomArray` would undermine our experiment.

## Implementation order

I'd suggest the following:

```text
1. AtomArray          ← You are here
2. Frame
3. Camera
4. Laser
5. Controller
6. Unit tests
7. Event
8. SimulationEngine
9. FaultInjector
10. BugFinder
11. Deterministic Replay
```

We can implement the hardware components synchronously first and introduce simulated timing afterwards.

## Your next task — Frame and Camera

### Frame

A frame should contain:

- Unique frame ID.
- Capture timestamp.
- Independent copy of atom coordinates.

### Camera

A camera should have:

- Reference to the `AtomArray` it observes.
- Frame ID counter.
- A `capture()` method.

Eventually, we should be able to do this:

```cpp
AtomArray grid(10, 10);
Camera camera(grid);

grid.add(42, 1, 1);

Frame first = camera.capture(0);

grid.move_atom(42, 3, 5);

Frame second = camera.capture(10);
```

And obtain:

```text
first:   atom 42 → (1, 1)
second:  atom 42 → (3, 5)
```

**The first frame must preserve its original coordinates even after the atom moves.**

This will give you a practical introduction to value semantics, references, const correctness and object lifetimes in C++.

I'd implement `Frame` next.