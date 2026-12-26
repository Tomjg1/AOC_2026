-- Why did I do this in lua?
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
--
-- yes
require"io"

local map = {}

map.data = io.read("*line")..'\n'
map.width = string.len(map.data)
map.data = map.data..io.read("*all")
map.length = string.len(map.data)//map.width
map.width = map.width - 1

function GetSquare(mp, x, y)
  assert (x<=mp.width, "x is out of bounds")
  assert (y<=mp.length, "y is out of bounds")
  local i = (y-1)*(mp.width+1)+x
  return string.sub(mp.data, i, i)
end

function CountSquares(mp,x,y)
  if x >= mp.width or y >= mp.length then
    return 0
  end
  local count = 0
  if GetSquare(mp, x,y) ~= '.' then
    for edge = 1, math.min(mp.length-y,mp.width-x) do
      if
        GetSquare(mp, x+edge, y) == "#" and
        GetSquare(mp, x, y+edge) == "#" and
        GetSquare(mp, x+edge, y+edge) == "#"
      then
        count=count+1
      end
    end
  end
  return count
end

function CountAllSquares(mp)
  local count = 0
  for x=1,map.width do
    for y=1,map.length do
      print ([[checking: ]], x,y)
      count = count + CountSquares(mp,x,y)
    end
  end
  return count
end

print(CountAllSquares(map))
