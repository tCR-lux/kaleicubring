#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

uniform float uTime;
uniform vec2  uResolution;
uniform float uMode;
uniform float uHitCount;
uniform float uMarbleSpin;
uniform float uCheckerSpin;
uniform float uWormAmp;
uniform float uBreath;

float hash(vec2 p){ return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453123); }

float noise(vec2 p){
    vec2 i=floor(p), f=fract(p), u=f*f*(3.0-2.0*f);
    return mix(mix(hash(i),hash(i+vec2(1,0)),u.x),
               mix(hash(i+vec2(0,1)),hash(i+vec2(1,1)),u.x),u.y);
}

float fbm(vec2 p){
    float v=0.0,a=0.5;
    for(int i=0;i<6;i++){ v+=a*noise(p); p=p*2.02+vec2(1.7,-1.3); a*=0.5; }
    return v;
}

mat2 rot(float a){ float s=sin(a),c=cos(a); return mat2(c,-s,s,c); }

vec2 tubeMap(vec2 uv, float time, float wormAmp, float spin, float breath){
    float angle=atan(uv.y,uv.x), radius=length(uv);
    float L=1.0/(radius+0.12)+time*1.15;
    float pulse=sin(L*2.8-time*3.1+angle*3.0);
    L*=mix(1.0,mix(0.72,1.34,0.5+0.5*pulse),wormAmp);
    float rb=1.0+breath*wormAmp*sin(L*3.8-time*4.0);
    L+=0.24*wormAmp*sin(L*1.7+angle*5.0-time*2.5);
    angle+=spin*time+0.15*wormAmp*sin(L*2.1-time*2.7);
    return vec2(L,(angle/3.14159265)*rb);
}

vec2 kaleidoFold(vec2 p, float segs){
    float angle=atan(p.y,p.x), radius=length(p);
    float sector=6.2831853/segs;
    float folded=abs(mod(angle+sector*0.5,sector)-sector*0.5);
    return vec2(cos(folded),sin(folded))*radius;
}

vec3 marbleVisual(vec2 uv, float time, float wormAmp, float spin, float breath){
    float radius=length(uv);
    vec2 tubeUv=tubeMap(uv,time,wormAmp,spin,breath);
    vec2 p=tubeUv*vec2(3.8,7.6);
    p*=rot(time*0.32+radius*2.2);
    float n1=fbm(p+vec2(time*0.5,-time*0.2));
    float n2=fbm(p.yx*1.35-vec2(time*0.25,time*0.4));
    float veins=0.5+0.5*sin(8.4*p.x+5.6*n1+3.4*n2+7.0*radius-time*2.4);
    vec3 a=vec3(0.06,0.09,0.18),b=vec3(0.16,0.42,0.68),c=vec3(0.90,0.93,1.00),d=vec3(0.24,0.16,0.32);
    vec3 col=mix(a,b,veins);
    col=mix(col,c,smoothstep(0.60,0.96,veins));
    col=mix(col,d,smoothstep(0.15,0.45,n2));
    float mask=smoothstep(0.98,0.38,radius)*smoothstep(0.04,0.18,radius);
    col*=mask+0.15;
    col+=pow(max(0.0,1.0-radius*0.8),2.2)*vec3(0.08,0.10,0.14);
    return col;
}

vec3 checkerVisual(vec2 uv, float time, float wormAmp, float spin, float breath){
    float radius=length(uv);
    vec2 tubeUv=tubeMap(uv,time*1.35,wormAmp,spin,breath);
    vec2 kp=vec2(tubeUv.y*3.14159265,tubeUv.x*0.28);
    kp=kaleidoFold(kp,14.0+floor(2.0+2.0*sin(time*0.5)));
    kp*=rot(time*0.45+radius*1.8);
    vec2 grid=kp*vec2(7.0,18.0);
    vec2 cell=floor(grid);
    float checker=mod(cell.x+cell.y,2.0);
    float warp=fbm(grid*0.35+vec2(time*0.3,-time*0.2));
    float stripe=0.5+0.5*sin(14.0*kp.y+warp*4.0-time*4.0);
    vec3 dA=vec3(0.04,0.03,0.08),dB=vec3(0.09,0.06,0.16);
    vec3 lA=vec3(0.92,0.86,0.36),lB=vec3(0.24,0.92,0.95);
    vec3 col=mix(mix(dA,dB,stripe),mix(lA,lB,smoothstep(0.15,0.85,warp)),checker);
    col+=wormAmp*(0.5+0.5*sin(tubeUv.x*6.0-time*6.5))*0.12;
    col+=smoothstep(0.72,1.0,fbm(grid*0.9-time))*0.16;
    float mask=smoothstep(1.02,0.40,radius)*smoothstep(0.05,0.16,radius);
    col*=(mask+0.12)*smoothstep(1.28,0.32,radius);
    return col;
}

void main(){
    vec2 uv=(gl_FragCoord.xy-0.5*uResolution.xy)/uResolution.y;
    vec3 col;
    if      (uMode<0.5) col=marbleVisual(uv,uTime,0.0,     uMarbleSpin,  uBreath);
    else if (uMode<1.5) col=marbleVisual(uv,uTime,uWormAmp,uMarbleSpin,  uBreath);
    else if (uMode<2.5) col=checkerVisual(uv,uTime,0.0,    uCheckerSpin, uBreath);
    else                col=checkerVisual(uv,uTime,uWormAmp,uCheckerSpin,uBreath);
    col+=clamp(uHitCount/56.0,0.0,1.0)*vec3(0.02,0.03,0.05);
    finalColor=vec4(col,1.0);
}
