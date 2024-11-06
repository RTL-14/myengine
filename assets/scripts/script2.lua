if( getX(2) == -150 and getY(2) < 80 ) then
	changePos(2, 0, 1)
end

if( getX(2) < 150 and getY(2) == 80 ) then
	changePos(2, 1, 0)
end

if( getX(2) == 150 and getY(2) > -80 ) then
	changePos(2, 0, -1)
end

if( getX(2) > -150 and getY(2) == -80 ) then
	changePos(2, -1, 0)
end