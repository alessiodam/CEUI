local driver = dofile("driver.lua")

local CANVAS = 6
local MOVING = 0.02
local FRAME_GAP_MS = 200

setup(function(calc)
  driver.start_tour(calc, CANVAS)
end)

test("canvas animates the wave and the ball", function(calc)
  driver.shows(calc, "canvas_start", MOVING)
  local before = calc:screen_hash()
  calc:run{ms = FRAME_GAP_MS}
  driver.idle(calc)
  expect(calc:screen_hash() ~= before):to_be(true)
end)

test("the animate toggle pauses the scene", function(calc)
  driver.tap(calc, "enter")
  driver.shows(calc, "canvas_paused", MOVING)
  local before = calc:screen_hash()
  calc:run{ms = FRAME_GAP_MS}
  driver.idle(calc)
  expect(calc:screen_hash()):to_be(before)
end)

test("the speed slider goes to its maximum", function(calc)
  driver.tap(calc, "down", "right", "right", "right")
  driver.shows(calc, "canvas_fast", MOVING)
end)
