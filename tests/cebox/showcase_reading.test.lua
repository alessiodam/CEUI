local driver = dofile("driver.lua")

local READING = 2
local PAGE_STEPS = 6
local END_STEPS = 40
local LARGE_END_STEPS = 90

setup(function(calc)
  driver.start_tour(calc, READING)
end)

test("reading starts at the top of the article", function(calc)
  driver.shows(calc, "reading_start")
end)

test("large text uses the bigger font", function(calc)
  driver.tap(calc, "enter")
  driver.shows(calc, "reading_large")
end)

test("down scrolls the article", function(calc)
  driver.repeat_tap(calc, "down", PAGE_STEPS)
  driver.shows(calc, "reading_scrolled")
end)

test("the article ends with the scroll caption", function(calc)
  driver.repeat_tap(calc, "down", END_STEPS)
  driver.shows(calc, "reading_end")
end)

test("large text scrolls to the end", function(calc)
  driver.tap(calc, "enter")
  driver.repeat_tap(calc, "down", LARGE_END_STEPS)
  driver.shows(calc, "reading_large_end")
end)
