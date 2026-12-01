local driver = dofile("driver.lua")

local CYCLES_PER_MS = 48000
local IDLE_CYCLES = CYCLES_PER_MS
local MAX_HITS = 20000
local RUN_LIMIT_MS = 1000
local HOME_FOCUS_BUDGET_MS = 130
local CONTROLS_FOCUS_BUDGET_MS = 60
local OPEN_BUDGET_MS = 480
local SCREENS = 7
local SETTLE_MS = 350
local CONTROLS_FOCUS_MOVES = 6

local function poll_address()
  local map = io.open("bin/CEUITOUR.map"):read("a")
  return tonumber(map:match("0x(%x+)%s+_ui__poll\n"), 16)
end

local POLL = poll_address()

local function measure(calc, key)
  local id = calc:breakpoint{address = POLL}
  calc:key(key, true)
  calc:run{ms = RUN_LIMIT_MS}
  local last, ms = calc:cycles(), nil
  for _ = 1, MAX_HITS do
    calc:run{ms = RUN_LIMIT_MS}
    local now = calc:cycles()
    if now - last > IDLE_CYCLES then
      ms = (now - last) / CYCLES_PER_MS
      break
    end
    last = now
  end
  calc:remove_breakpoint(id)
  calc:key(key, false)
  calc:run{ms = SETTLE_MS}
  expect(ms):to_be_truthy()
  return ms
end

local function expect_within(times, budget)
  local worst = 0
  for _, entry in ipairs(times) do
    print(string.format("%s: %.1f ms, budget %d ms", entry.label, entry.ms, budget))
    worst = math.max(worst, entry.ms)
  end
  expect(worst <= budget):to_be(true)
end

setup(function(calc)
  driver.start_tour(calc)
end)

test("moving focus down the home list stays within budget", function(calc)
  local times = {}
  for row = 2, SCREENS do
    times[#times + 1] = {label = "home focus to row " .. row, ms = measure(calc, "down")}
  end
  expect_within(times, HOME_FOCUS_BUDGET_MS)
end)

test("moving focus in Controls stays within budget", function(calc)
  driver.tap(calc, "enter")
  calc:run{ms = 500}
  local times = {}
  for step = 1, CONTROLS_FOCUS_MOVES do
    times[#times + 1] = {label = "controls focus step " .. step, ms = measure(calc, "down")}
  end
  expect_within(times, CONTROLS_FOCUS_BUDGET_MS)
end)

test("opening each screen from home stays within budget", function(calc)
  local times = {}
  for row = 1, SCREENS do
    times[#times + 1] = {label = "open screen " .. row, ms = measure(calc, "enter")}
    driver.tap(calc, "clear", "down")
  end
  expect_within(times, OPEN_BUDGET_MS)
end)
