# Builds the 720x320 store banner per platform from the store screenshots.
# Usage (from the repository root): python3 tools/banner.py
import os
from PIL import Image, ImageDraw, ImageFont
ROOT=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..')
SRC=os.path.join(ROOT,'store','screenshots'); OUT=os.path.join(ROOT,'store','banners'); FONTS=os.path.join(ROOT,'resources','fonts')
W,H=720,320
title=ImageFont.truetype(f'{FONTS}/NotoSerif-Bold.ttf',46)
sub=ImageFont.truetype(f'{FONTS}/NotoSerif-Regular.ttf',20)
small=ImageFont.truetype(f'{FONTS}/NotoSerif-Regular.ttf',15)

def framed(p, i, scale):
    im=Image.open(f'{SRC}/{p}_{i}.png').convert('RGB')
    im=im.resize((int(im.width*scale),int(im.height*scale)),Image.LANCZOS)
    b=max(8,int(10*scale)); fw,fh=im.width+2*b,im.height+2*b
    fr=Image.new('RGBA',(fw,fh),(0,0,0,0)); d=ImageDraw.Draw(fr)
    if p=='gabbro':
        d.ellipse([0,0,fw-1,fh-1],fill=(58,58,62))
        d.ellipse([3,3,fw-4,fh-4],fill=(32,32,35))
        m=Image.new('L',im.size,0); ImageDraw.Draw(m).ellipse([0,0,im.width-1,im.height-1],fill=255)
        fr.paste(im,(b,b),m)
    else:
        d.rounded_rectangle([0,0,fw-1,fh-1],radius=b*2,fill=(58,58,62))
        d.rounded_rectangle([3,3,fw-4,fh-4],radius=b*2-2,fill=(32,32,35))
        fr.paste(im,(b,b))
    return fr

for p in ['basalt','emery','gabbro']:
    o=Image.new('RGB',(W,H),(18,18,20)); d=ImageDraw.Draw(o)
    d.text((40,92),'Text Watch',font=title,fill=(245,245,245))
    d.text((42,154),'The time in words',font=sub,fill=(230,170,130))
    d.text((42,186),'Deutsch · English · Nederlands',font=small,fill=(190,190,190))
    d.text((42,208),'Français · Español · Italiano',font=small,fill=(190,190,190))
    target_h={'basalt':250,'emery':250,'gabbro':230}[p]
    h0=Image.open(f'{SRC}/{p}_1.png').height
    sc=target_h/h0*0.74
    a=framed(p,1,sc); bb=framed(p,3,sc*0.86)
    x2=W-30-bb.width; o.paste(bb,(x2,H-bb.height-22),bb)
    x1=x2-a.width-18; assert x1>320, x1; o.paste(a,(x1,(H-a.height)//2-6),a)
    o.save(f'{OUT}/{p}_banner.png')
print('ok')
