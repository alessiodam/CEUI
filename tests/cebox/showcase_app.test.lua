local driver = dofile("driver.lua")

local INSTALL_MS = 25000
local BOOT_MS = 6000
local MENU_MS = 500
local APP_ENTRY = "2"
local FILES = 4

setup(function(calc)
  calc:send("bin/TOURAP.0.8xv")
  calc:send("bin/TOURAP.1.8xv")
  calc:send("bin/TOURINS.8xp")
  calc:launch("TOURINS")
  calc:run{ms = INSTALL_MS}
  calc:reset()
  calc:run{ms = BOOT_MS}
  driver.tap(calc, "clear")
  driver.install_libs(calc)
  calc:press("clear")
  calc:press("apps")
  calc:run{ms = MENU_MS}
  driver.tap(calc, APP_ENTRY)
  calc:run{ms = BOOT_MS}
end)

test("the showcase app starts on the home list like the program", function(calc)
  driver.shows(calc, "home_start")
end)

test("the showcase app opens Files with its 500 rows", function(calc)
  driver.repeat_tap(calc, "down", FILES - 1)
  driver.tap(calc, "enter")
  driver.shows(calc, "files_start")
end)
