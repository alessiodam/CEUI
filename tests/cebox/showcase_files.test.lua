local driver = dofile("driver.lua")

local FILES = 4

setup(function(calc)
  driver.start_tour(calc, FILES)
end)

local function open_row_menu(calc)
  driver.tap(calc, "down", "down", "enter")
end

test("files start sorted by name", function(calc)
  driver.shows(calc, "files_start")
end)

test("files sort by size", function(calc)
  driver.tap(calc, "right")
  driver.shows(calc, "files_by_size")
end)

test("files sort by type", function(calc)
  driver.tap(calc, "right", "right")
  driver.shows(calc, "files_by_type")
end)

test("enter on a row opens its menu", function(calc)
  open_row_menu(calc)
  driver.shows(calc, "files_row_menu")
end)

test("open shows the size of the file in a toast", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "enter")
  driver.shows(calc, "files_open")
end)

test("rename opens a dialog with the current name", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "down", "enter")
  driver.shows(calc, "files_rename_dialog")
end)

test("rename with a valid name changes the row", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "down", "enter", "clear", "math", "apps", "prgm", "enter")
  driver.shows(calc, "files_renamed")
end)

test("rename with a name starting with a digit shows a message", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "down", "enter", "clear", "alpha", "alpha", "1", "enter")
  driver.shows(calc, "files_rename_invalid")
end)

test("delete asks to confirm", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "down", "down", "enter")
  driver.shows(calc, "files_delete_confirm")
end)

test("confirming delete removes the row", function(calc)
  open_row_menu(calc)
  driver.tap(calc, "down", "down", "enter", "right", "enter")
  driver.shows(calc, "files_deleted")
end)
