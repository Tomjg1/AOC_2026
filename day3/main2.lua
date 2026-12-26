local map = {}

map.data = io.read("*line")..'\n'
map.width = string.len(map.data)
map.data = map.data..io.read("*all")
map.length = string.len(map.data)//map.width
map.width = map.width - 1

function GetSquare(mp, x, y)
  if
    x>mp.width or y>mp.length or
    x<1 or y<1
  then
    return '.'
  end
  local i = (y-1)*(mp.width+1)+x
  return string.sub(mp.data, i, i)
end


function CheckSquare(mp, x, y, edge, rot)
  assert(rot<edge, "rot must be less than edge")
  return GetSquare(mp, x+edge-rot, y+rot) == "#" and
  GetSquare(mp, x-rot, y+edge-rot) == "#" and
  GetSquare(mp, x+edge-rot*2, y+edge) == "#"
end

function CountSquares(mp,x,y)
  if x >= mp.width or y >= mp.length then
    return 0
  end
  local count = 0
  if GetSquare(mp, x,y) ~= '.' then
    for edge = 1, math.max(mp.length-y,mp.width-x) do
      for rot = 0, edge-1 do
        if
          CheckSquare(mp,x,y,edge,rot)
        then
          count=count+1
        end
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
