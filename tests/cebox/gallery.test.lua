local driver = dofile("driver.lua")

local THEMES = {"default", "dark", "classic", "contrast"}
local VALUES_STEPS = 15
local BOTTOM_STEPS = 40

setup(function(calc)
  driver.install_libs(calc)
end)

for _, theme in ipairs(THEMES) do
  describe(theme, function()
    before_each(function(calc)
      calc:send("bin/GALLERY_" .. theme:upper() .. ".8xp")
      driver.map = "bin/GALLERY_" .. theme:upper() .. ".map"
      driver.launch(calc, "GALLERY")
    end)

    test("shows the top of the page", function(calc)
      driver.shows(calc, "gallery_" .. theme .. "_top")
    end)

    test("scrolls to the values", function(calc)
      driver.repeat_tap(calc, "down", VALUES_STEPS)
      driver.shows(calc, "gallery_" .. theme .. "_values")
    end)

    test("scrolls to the bottom", function(calc)
      driver.repeat_tap(calc, "down", BOTTOM_STEPS)
      driver.shows(calc, "gallery_" .. theme .. "_bottom")
    end)

    test("opens the modal", function(calc)
      driver.tap(calc, "yequ")
      driver.shows(calc, "gallery_" .. theme .. "_modal")
    end)

    test("opens the menu", function(calc)
      driver.tap(calc, "window")
      driver.shows(calc, "gallery_" .. theme .. "_menu")
    end)

    test("opens the message", function(calc)
      driver.tap(calc, "trace")
      driver.shows(calc, "gallery_" .. theme .. "_message")
    end)

    test("shows a toast", function(calc)
      driver.tap(calc, "zoom")
      driver.shows(calc, "gallery_" .. theme .. "_toast")
    end)
  end)
end
