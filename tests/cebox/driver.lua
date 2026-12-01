local driver = {}

local LAUNCH_MS = 2500
local HOLD_MS = 50
local SETTLE_MS = 350
local SHOT_MS = 500
local IDLE_LIMIT_MS = 2000

local polls = {}

local function poll_address(map)
  if not polls[map] then
    local text = io.open(map):read("a")
    polls[map] = tonumber(text:match("0x(%x+)%s+_ui__poll\n"), 16)
  end
  return polls[map]
end

function driver.install_libs(calc)
  calc:send("libs/libload.8xv")
  calc:send("libs/graphx.8xv")
  calc:send("libs/keypadc.8xv")
end

function driver.install(calc, program)
  driver.install_libs(calc)
  calc:send("bin/" .. program .. ".8xp")
  driver.map = "bin/" .. program .. ".map"
end

function driver.launch(calc, name)
  calc:launch(name)
  calc:run{ms = LAUNCH_MS}
end

function driver.tap(calc, ...)
  for _, key in ipairs({...}) do
    calc:key(key, true)
    calc:run{ms = HOLD_MS}
    calc:key(key, false)
    calc:run{ms = SETTLE_MS}
  end
end

function driver.repeat_tap(calc, key, times)
  for _ = 1, times do driver.tap(calc, key) end
end

function driver.start_tour(calc, row)
  driver.install(calc, "CEUITOUR")
  driver.launch(calc, "CEUITOUR")
  if row then
    driver.repeat_tap(calc, "down", row - 1)
    driver.tap(calc, "enter")
  end
end

function driver.idle(calc)
  calc:run{ms = SHOT_MS}
  if driver.map then
    local id = calc:breakpoint{address = poll_address(driver.map)}
    calc:run{ms = IDLE_LIMIT_MS}
    calc:remove_breakpoint(id)
  end
end

function driver.shows(calc, golden, tolerance)
  driver.idle(calc)
  expect_screen(calc):to_match("golden/" .. golden .. ".png", tolerance)
end

return driver
