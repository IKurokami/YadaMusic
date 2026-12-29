-- SPDX-License-Identifier: GPL-3.0-only
local sin,cos,pi=math.sin,math.cos,math.pi
-- One charge, a white-hot core and two expanding pressure waves. Keep
-- these in screen space so the rings stay centred as the wing recoils.
local function pulse(nx,ny,px,py,k,age)
    local s=.64+k
    local function halo(x,y,r,color,alpha)
        draw("box",x-r,y-r,2*r,2*r,r,color,alpha)
    end
    local function ring(r,width,color,alpha)
        local ax,ay=px+r,py
        for i=1,28 do
            local t=i*pi/14
            local bx,by=px+r*cos(t),py+r*sin(t)
            draw("line",ax,ay,bx,by,width,color,alpha)
            ax,ay=bx,by
        end
    end
    if age<0 then
        local q=(age+.32)/.32
        for i=1,7 do
            local t=i*2*pi/7+2*q
            local r=s*(5+32*(1-q)^2)
            local dx,dy=cos(t)*r,sin(t)*r
            draw("line",nx+dx,ny+dy,nx+dx*.5,ny+dy*.5,1.7*s,0x8adfff,q)
        end
        halo(nx,ny,14*q*s,0x288aff,.36*q)
        halo(nx,ny,6*q*s,0xdfffff,q)
        return
    end
    local fade=1-age/.46
    local power=math.max(0,1-age/.29)
    if power>0 then
        local w=s*power
        draw("line",nx,ny,px,py,29*w,0x1568ff,.29*power)
        draw("line",nx,ny,px,py,15*w,0x298fff,.76*power)
        draw("line",nx,ny,px,py,8*w,0x6dfaff,power)
        draw("line",nx,ny,px,py,4*w,0xffffff,math.sqrt(power))
        halo(nx,ny,9*w,0xd6ffff,power)
        halo(px,py,26*w,0x388dff,.5*power)
        halo(px,py,11*w,0xffffff,power)
    end
    local r=s*(7+49*(1-fade^3))
    ring(r,.8+2*s*fade,0x61dfff,.88*fade)
    ring(.63*r,1.4*s,0xffffff,.84*fade^2)
    for i=1,11 do
        local t=i*2*pi/11
        local reach=r*(1.14+.28*sin(i*17))
        local dx,dy=cos(t)*reach,sin(t)*reach
        draw("line",px+dx,py+dy,px+dx*(1-.49*fade),py+dy*(1-.49*fade),1.6*s,0xb8faff,fade)
    end
end

return function(a,o,x,y,k,turn,bank,roll,phase,crest,boost,vx,vy,shot,px,py,burst)
    local forward,down=sin(turn),cos(turn)
    local glow=math.min(1,math.sqrt(vx*vx+vy*vy)/1250+boost+crest)
    local spin=roll==2 and -1 or 1
    if o.trail=="On" and glow>.07 then
        for side=-1,1,2 do
            local function point(s)
                local angle=bank+spin*(phase*2*pi-s*crest*2.6)
                local wing=side*83*k*cos(angle)
                local back=k*(24+s*(36+105*glow))
                local drift=bank*s*s*44*k
                return x-back*forward+(wing+drift)*down,y-back*down-(wing+drift)*forward
            end
            local ax,ay=point(0)
            for j=1,7 do
                local bx,by=point(j/7)
                local fade=(1-(j-1)/7)*glow
                draw("line",ax,ay,bx,by,1.1+k*3*fade,0x229dff,.34*fade)
                draw("line",ax,ay,bx,by,.8+k*fade,0xc9f7ff,.92*fade)
                ax,ay=bx,by
            end
        end
    end
    if boost>.03 then
        for side=-1,1,2 do
            local ex=x-k*17*forward+side*k*15*down
            local ey=y-k*17*down-side*k*15*forward
            local plume=k*(29+boost*(45+5*sin(a.time*38)))
            draw("line",ex,ey,ex-plume*forward,ey-plume*down,10*k,0x229aff,.36*boost)
            draw("line",ex,ey,ex-plume*.8*forward,ey-plume*.8*down,4*k,0xdcf9ff,.9*boost)
        end
    end
    if burst>-.32 and burst<.46 then
        pulse(x+43.5*k*forward,y+43.5*k*down,a.x,a.y,k,burst)
    end
    local age=a.time-shot
    if shot<=0 or age>=.18 then return end
    local v=age/.18
    local u=math.min(1,v*5)
    local nx,ny=x+43.5*k*forward,y+43.5*k*down
    local ex,ey=nx+(px-nx)*u,ny+(py-ny)*u
    if (x-px)^2+(y-py)^2>(90*k)^2 then
        draw("line",nx,ny,ex,ey,12*k,0x2585ff,.46*(1-v))
        draw("line",nx,ny,ex,ey,4*k,0xcfffff,1-v)
    end
    local r=(5+v*23)*k
    draw("box",ex-r,ey-r,2*r,2*r,r,0x63dbff,(1-v)*.6)
    draw("box",ex-2,ey-2,4,4,2,0xffffff,1-v)
end