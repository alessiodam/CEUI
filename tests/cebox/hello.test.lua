local driver = dofile("driver.lua")

setup(function(calc)
  driver.install(calc, "HELLOUI")
  driver.launch(calc, "HELLOUI")
end)

test("hello starts with no presses", function(calc)
  driver.shows(calc, "hello_start")
end)

test("hello counts three presses of enter", function(calc)
  driver.tap(calc, "enter", "enter", "enter")
  driver.shows(calc, "hello_three_presses")
end)

test("hello quits to the home screen with graph", function(calc)
  driver.tap(calc, "graph")
  driver.shows(calc, "hello_quit")
end)
