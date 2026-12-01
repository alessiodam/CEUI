local driver = dofile("driver.lua")

local INSTALL_MS = 15000
local BOOT_MS = 6000
local MENU_MS = 500
local APP_ENTRY = "2"

setup(function(calc)
  calc:send("bin/HELLOAP.0.8xv")
  calc:send("bin/HELLOINS.8xp")
  calc:launch("HELLOINS")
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

test("the hello app starts like the program", function(calc)
  driver.shows(calc, "hello_start")
end)

test("the hello app counts three presses of enter", function(calc)
  driver.tap(calc, "enter", "enter", "enter")
  driver.shows(calc, "hello_three_presses")
end)

test("graph quits the hello app to the home screen", function(calc)
  driver.tap(calc, "graph")
  driver.shows(calc, "hello_app_quit")
end)
