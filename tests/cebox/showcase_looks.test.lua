local driver = dofile("driver.lua")

local LOOKS = 7
local CHANNEL_STEPS = 6
local BOTTOM_STEPS = 12

setup(function(calc)
  driver.start_tour(calc, LOOKS)
end)

test("looks start in light mode with the blue accent", function(calc)
  driver.shows(calc, "looks_start")
end)

test("the dark mode toggle switches the palette", function(calc)
  driver.tap(calc, "enter")
  driver.shows(calc, "looks_dark")
end)

test("the accent choice picks green", function(calc)
  driver.tap(calc, "down", "right")
  driver.shows(calc, "looks_green")
end)

test("the custom accent shows sliders that change the color", function(calc)
  driver.tap(calc, "down", "left", "down")
  driver.repeat_tap(calc, "right", CHANNEL_STEPS)
  driver.tap(calc, "down")
  driver.repeat_tap(calc, "right", CHANNEL_STEPS)
  driver.shows(calc, "looks_custom")
end)

test("the custom accent in dark mode", function(calc)
  driver.tap(calc, "enter", "down", "left", "down")
  driver.repeat_tap(calc, "left", CHANNEL_STEPS)
  driver.shows(calc, "looks_custom_dark")
end)

test("the button styles at the bottom", function(calc)
  driver.repeat_tap(calc, "down", BOTTOM_STEPS)
  driver.shows(calc, "looks_button_styles")
end)
