-- SPDX-License-Identifier: GPL-3.0-only
local sin, cos, pi = math.sin, math.cos, math.pi
local function clamp(v,lo,hi) return math.max(lo,math.min(v,hi)) end
local function smooth(u)
    u=clamp(u,0,1)
    return u*u*(3-2*u)
end
local function wrap(v) return math.atan(sin(v),cos(v)) end

-- Slide the centre of the orbit inwards near an edge. Only its centre
-- moves: the impact point always remains the actual pointer.
local function orbit(a,tx,ty,size,edge,idle,age)
    local radius=math.min(86+62*size,math.min(a.width,a.height)*.46-edge)
    local ox=clamp(tx,edge+radius,a.width-edge-radius)-tx
    local oy=clamp(ty,edge+radius,a.height-edge-radius)-ty
    local finish=.68
    if ox*ox+oy*oy>1 then finish=math.atan(ox,-oy) end
    local sweep=2*pi+1.47
    local angle=finish-sweep*(1-smooth((idle-.82)/1.74))
    local kick=math.max(0,age)*18
    local r=radius+size*54*kick*math.exp(-kick)
    return ox+r*sin(angle),oy-r*cos(angle)
end

return function(a,o)
    local m,t = a.memory,a.time
    local size = math.min(tonumber(o.size)/100,a.width/144,a.height/144)
    local tx,ty = a.width-62*size-18,a.height*.58
    local preview = a.stageX and (not a.inside or a.reduced)
    if preview then
        tx,ty = a.stageX,a.stageY
        size = math.min(size,a.stageHeight/174,a.stageWidth/210)
    elseif not a.reduced then
        if a.inside then tx,ty = a.x,a.y
        elseif m[7]==1 then tx,ty = m[8],m[9] end
    end
    if a.reduced then
        draw("model",tx,ty,.55*size,0,0,"b2",1,0,0)
        return
    end

    local x,y,vx,vy,turn,bank = m[1],m[2],m[3],m[4],m[5],m[6]
    if m[7]==0 then x,y=tx,ty end
    local shot,px,py,last = m[10],m[11],m[12],m[13]
    if m[7]==0 or not a.inside or tx~=m[8] or ty~=m[9] or a.click~=0 or
        a.wheel~=0 or a.pressed~=0 or a.refreshing or t-m[18]>.3 then last=t end
    if a.click~=0 and not a.refreshing then
        shot,px,py=t,a.clickX or tx,a.clickY or ty
    end

    -- Roll around the mesh's longitudinal axis. Never restart mid-turn.
    -- Wheel bursts can queue one extra pass, even if the sign reverses.
    local roll,start,queued,boost=m[14],m[15],m[16],m[17]
    local duration=.46
    if roll~=0 and t-start>=duration then
        roll,start,queued=queued,start+duration,0
        if t-start>=duration then roll=0 end
    end
    if a.refreshing then
        roll,queued,shot=0,0,0
    elseif a.wheel~=0 then
        local dir=a.wheel>0 and 1 or 2
        if roll==0 then
            roll,start=dir,t
            if math.abs(a.wheel)>1 then queued=dir end
        else queued=dir end
    end
    local u=roll~=0 and clamp((t-start)/duration,0,1) or 0
    local phase=smooth(u)
    local crest=sin(u*pi)^2
    local held=a.inside and (a.pressed&1)~=0 and not a.refreshing
    boost=boost+((held and 1 or 0)-boost)*(1-math.exp(-a.dt*(held and 13 or 8)))

    local timeout=({["5 s"]=5,["10 s"]=10,["20 s"]=20,Never=999999})[o.rest]
    local idle=t-last
    local age=idle-2.78
    local edge=34*size
    local gx,gy=tx,ty-(preview and 0 or 31*size)
    local speed=({Slow=17,Natural=34,Quick=49})[o.pace]+boost*13
    local lock=0
    local coast=smooth((age-.65)/.4)
    if a.inside and idle>.82 and idle<timeout then
        local blend=smooth((idle-.82)/.39)*(1-smooth((age-.27)/.77))
        local loiter=smooth((age-.35)/.82)*smooth((timeout-idle)/.86)
        local dx,dy=orbit(a,tx,ty,size,edge,idle,age)
        gx=gx+blend*dx+loiter*size*29*sin(age*2.4)
        gy=gy+blend*(dy+31*size)-loiter*size*12*sin(age*4.8)
        lock=smooth((idle-2.06)/.43)*(1-smooth((age-.25)/.6))
        speed=speed+blend*math.max(0,46-speed)
    end
    gx,gy=clamp(gx,edge,a.width-edge),clamp(gy,edge,a.height-edge)
    local remaining=math.min(a.dt,.075)
    while remaining>0 do
        local dt=math.min(remaining,1/240)
        remaining=remaining-dt
        vx=vx+((gx-x)*speed*speed-1.58*speed*vx)*dt
        vy=vy+((gy-y)*speed*speed-1.58*speed*vy)*dt
        x,y=x+vx*dt,y+vy*dt
        -- Fade out the velocity heading near zero speed instead of
        -- flipping the nose as the spring crosses its equilibrium.
        local travel=smooth(math.sqrt(vx*vx+vy*vy)/130)*(1-coast)
        local delta=wrap(-turn)
        delta=delta+travel*wrap(math.atan(vx,vy)-turn-delta)+coast*clamp(vx/270,-.45,.45)
        delta=wrap(delta+lock*wrap(math.atan(tx-x,ty-y)-turn-delta))
        turn=turn+clamp(delta*(1-math.exp(-20*dt)),-15*dt,15*dt)
        bank=bank+(clamp(delta*.72,-.78,.78)-bank)*(1-math.exp(-14*dt))
    end
    x=clamp(x,edge,a.width-edge)
    y=clamp(y,edge,a.height-edge)
    local k=.55*size*(1+.17*crest+.06*boost)
    local cx,cy=x,y-crest*size*13
    if not a.refreshing then
        use("wake.lua")(a,o,cx,cy,k,turn,bank,roll,phase,crest,boost,vx,vy,shot,px,py,age)
    end
    local active=(a.inside and idle<timeout) or roll~=0 or boost>.001
        or math.abs(x-gx)+math.abs(y-gy)>.02 or vx*vx+vy*vy>.04
        or math.abs(wrap(turn))+math.abs(bank)>.001
    draw("model",cx,cy,k,turn,bank,"b2",1,roll,phase,active and not a.refreshing)
    -- Carry only a single turn across frames to preserve angular precision.
    for i,v in ipairs({x,y,vx,vy,wrap(turn),bank,1,tx,ty,shot,px,py,last,roll,start,queued,boost,t}) do remember(i,v) end
end