// 钥匙托盘图标的离线生成器：几何命中 → 4x4 超采样 → BGRA／AND mask → 多尺寸 ICO。
// 直接运行会覆盖指定源码资源，且路径相对当前 cwd；检查和运行产品不会自动调用它。

// 纯 Node 位图来源：超采样绘制透明钥匙，无运行时依赖。
const fs=require('fs');const sizes=[16,20,24,32,48];
// 使用固定32单位设计坐标判断圆环／斜杆／齿形；这是形状定义，不是图像文件读取。
function pixel(x,y){const r=Math.hypot(x-10,y-10);const ring=r<7&&r>3;const shaft=x>=14&&x<=27&&Math.abs(y-x)<2.4;const teeth=(x>=21&&x<=24&&y>=25&&y<=29)||(x>=26&&x<=29&&y>=26&&y<=29);return ring||shaft||teeth;}
// 每尺寸写 DIB：颜色像素自底向上，透明像素还设置1-bit AND mask，供 Windows 小图标兼容。
function bitmap(n){const stride=Math.ceil(n/32)*4,b=Buffer.alloc(40+n*n*4+stride*n);b.writeUInt32LE(40);b.writeInt32LE(n,4);b.writeInt32LE(n*2,8);b.writeUInt16LE(1,12);b.writeUInt16LE(32,14);for(let y=0;y<n;y++)for(let x=0;x<n;x++){let a=0,edge=0;for(let sy=0;sy<4;sy++)for(let sx=0;sx<4;sx++){const u=(x+(sx+.5)/4)*32/n,v=(y+(sy+.5)/4)*32/n;if(pixel(u,v)){a++;if(!pixel(u-.8,v)||!pixel(u+.8,v)||!pixel(u,v-.8)||!pixel(u,v+.8))edge++;}}const p=40+((n-1-y)*n+x)*4;const t=a?edge/a:0;b[p]=255*(1-t)+96*t;b[p+1]=255*(1-t)+158*t;b[p+2]=255*(1-t)+20*t;b[p+3]=Math.round(a*255/16);if(a===0)b[40+n*n*4+(n-1-y)*stride+(x>>3)]|=128>>(x%8);}return b;}
// ICO 目录项记录每个 DIB 的字节长度和偏移，最后一次拼接输出，保留透明通道。
const parts=sizes.map(bitmap),header=Buffer.alloc(6+sizes.length*16);header.writeUInt16LE(1,2);header.writeUInt16LE(sizes.length,4);let offset=header.length;parts.forEach((b,i)=>{const p=6+i*16;header[p]=header[p+1]=sizes[i];header.writeUInt16LE(1,p+4);header.writeUInt16LE(32,p+6);header.writeUInt32LE(b.length,p+8);header.writeUInt32LE(offset,p+12);offset+=b.length;});fs.writeFileSync('src/pipeline/L2-Common/assets/CredLedgerProxy.ico',Buffer.concat([header,...parts]));
