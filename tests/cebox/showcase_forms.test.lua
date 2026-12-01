local driver = dofile("driver.lua")

local FORMS = 3
local NAME_TO_CLEAR = 10
local PASSWORD_TO_CLEAR = 9
local NAME_TO_NOTES = 6

setup(function(calc)
  driver.start_tour(calc, FORMS)
end)

local function create_with_password(calc, ...)
  driver.tap(calc, "math", "recip", "math", "down", ...)
  driver.repeat_tap(calc, "down", PASSWORD_TO_CLEAR)
  driver.tap(calc, "right", "enter")
end

test("forms start with the name field focused in upper case", function(calc)
  driver.shows(calc, "forms_start")
end)

test("the name field types upper case letters", function(calc)
  driver.tap(calc, "math", "recip", "math")
  driver.shows(calc, "forms_name_upper")
end)

test("alpha switches the name field to lower case and numbers", function(calc)
  driver.tap(calc, "math", "alpha", "apps", "alpha", "1", "2")
  driver.shows(calc, "forms_name_modes")
end)

test("the password field hides what is typed", function(calc)
  driver.tap(calc, "math", "recip", "math", "enter", "math", "apps", "prgm")
  driver.shows(calc, "forms_password_hidden")
end)

test("create without a name shows a message", function(calc)
  driver.repeat_tap(calc, "down", NAME_TO_CLEAR)
  driver.tap(calc, "right", "enter")
  driver.shows(calc, "forms_missing_name")
end)

test("create with a short password shows a message", function(calc)
  create_with_password(calc, "math", "apps", "prgm")
  driver.shows(calc, "forms_short_password")
end)

test("create with a valid form asks to confirm", function(calc)
  create_with_password(calc, "math", "apps", "prgm", "recip")
  driver.shows(calc, "forms_confirm")
end)

test("confirming shows a welcome toast and clears the form", function(calc)
  create_with_password(calc, "math", "apps", "prgm", "recip")
  driver.tap(calc, "right", "enter")
  driver.shows(calc, "forms_welcome")
end)

test("the notes area takes several lines", function(calc)
  driver.repeat_tap(calc, "down", NAME_TO_NOTES)
  driver.tap(calc, "power", "square", "enter", "7", "lparen")
  driver.shows(calc, "forms_notes")
end)
