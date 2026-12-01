local driver = dofile("driver.lua")

local CONTROLS = 1
local DOWNLOAD_HALF_MS = 4000
local DOWNLOAD_DONE_MS = 7500
local PROGRESS_MOVES = 0.02

setup(function(calc)
  driver.start_tour(calc, CONTROLS)
end)

test("controls start with Plain focused", function(calc)
  driver.shows(calc, "controls_start")
end)

test("buttons count presses", function(calc)
  driver.tap(calc, "enter", "enter", "right", "enter")
  driver.shows(calc, "controls_three_presses")
end)

test("toggles turn Sound off and Wi-Fi on", function(calc)
  driver.tap(calc, "down", "enter", "down", "enter")
  driver.shows(calc, "controls_toggles")
end)

test("the lock check disables the choices", function(calc)
  driver.repeat_tap(calc, "down", 3)
  driver.tap(calc, "enter")
  driver.shows(calc, "controls_locked")
end)

test("choice moves right to Sci", function(calc)
  driver.repeat_tap(calc, "down", 4)
  driver.tap(calc, "right")
  driver.shows(calc, "controls_choice_right")
end)

test("choice wraps left to Eng", function(calc)
  driver.repeat_tap(calc, "down", 4)
  driver.tap(calc, "left")
  driver.shows(calc, "controls_choice_left")
end)

test("select opens its menu", function(calc)
  driver.repeat_tap(calc, "down", 6)
  driver.tap(calc, "enter")
  driver.shows(calc, "controls_select_open")
end)

test("select picks Large from its menu", function(calc)
  driver.repeat_tap(calc, "down", 6)
  driver.tap(calc, "enter", "down", "down", "enter")
  driver.shows(calc, "controls_select_large")
end)

test("slider moves right and number takes typed digits", function(calc)
  driver.repeat_tap(calc, "down", 7)
  driver.repeat_tap(calc, "right", 3)
  driver.tap(calc, "down", "down", "4", "2")
  driver.shows(calc, "controls_slider_number")
end)

test("download shows progress and a spinner", function(calc)
  driver.repeat_tap(calc, "down", 13)
  driver.tap(calc, "enter", "down", "down")
  calc:run{ms = DOWNLOAD_HALF_MS}
  driver.shows(calc, "controls_downloading", PROGRESS_MOVES)
end)

test("download finishes with a toast", function(calc)
  driver.repeat_tap(calc, "down", 13)
  driver.tap(calc, "enter", "down", "down")
  calc:run{ms = DOWNLOAD_DONE_MS}
  driver.shows(calc, "controls_download_done")
end)
