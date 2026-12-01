local driver = dofile("driver.lua")

local LAYOUT = 5

setup(function(calc)
  driver.start_tour(calc, LAYOUT)
end)

test("layout starts on the launcher tab", function(calc)
  driver.shows(calc, "layout_launcher")
end)

test("the launcher starts Files with a toast", function(calc)
  driver.tap(calc, "down", "right", "enter")
  driver.shows(calc, "layout_launcher_toast")
end)

test("right switches to the panels tab", function(calc)
  driver.tap(calc, "right")
  driver.shows(calc, "layout_panels")
end)

test("the keypad tab shows a calculator", function(calc)
  driver.tap(calc, "right", "right")
  driver.shows(calc, "layout_keypad")
end)

test("the keypad multiplies 9 by 8", function(calc)
  driver.tap(calc, "right", "right", "down", "enter")
  driver.tap(calc, "right", "down", "enter")
  driver.tap(calc, "up", "left", "left", "enter")
  driver.tap(calc, "down", "down", "down", "right", "enter")
  driver.shows(calc, "layout_keypad_product")
end)
