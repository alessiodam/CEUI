local driver = dofile("driver.lua")

setup(function(calc)
  driver.start_tour(calc)
end)

test("home lists the seven screens", function(calc)
  driver.shows(calc, "home_start")
end)

test("home moves focus down to Files", function(calc)
  driver.repeat_tap(calc, "down", 3)
  driver.shows(calc, "home_files_focused")
end)

test("home switches to dark mode with y=", function(calc)
  driver.tap(calc, "yequ")
  driver.shows(calc, "home_dark")
end)

test("home opens Controls with enter", function(calc)
  driver.tap(calc, "enter")
  driver.shows(calc, "home_opens_controls")
end)

test("clear goes back home with the same row focused", function(calc)
  driver.repeat_tap(calc, "down", 4)
  driver.tap(calc, "enter", "clear")
  driver.shows(calc, "home_back_from_layout")
end)
