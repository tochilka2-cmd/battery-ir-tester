// Создано make_page.py из web/index.html — не править вручную
#pragma once
#include <pgmspace.h>
static const char PAGE_HTML[] PROGMEM = R"PAGE(<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#000000">
<meta name="mobile-web-app-capable" content="yes">
<title>IR тестер</title>
<style>
:root{color-scheme:dark;--bg:#14161a;--card:#1f2228;--line:#2e333b;--ink:#eef1f5;--mut:#9aa3ae;--acc:#3d8bff;--ok:#2fbf71;--mid:#f0a81e;--bad:#ff5a4f}
*{box-sizing:border-box;min-width:0}
html,body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.45 system-ui,-apple-system,Roboto,sans-serif}
main{max-width:560px;margin:0 auto;padding:max(12px,env(safe-area-inset-top)) 14px 40px}
header{display:flex;align-items:center;justify-content:space-between;gap:10px;margin:4px 0 12px}
h1{font-size:20px;margin:0}
.pill{font-size:14px;padding:5px 11px;border-radius:20px;background:var(--card);color:var(--mut)}
.pill.on{color:var(--ok)}.pill.off{color:var(--bad)}
.card{background:var(--card);border-radius:16px;padding:16px;margin-bottom:12px}
#big{text-align:center;padding:22px 16px}
#status{color:var(--mut);font-size:15px;min-height:22px}
#r{font-size:76px;font-weight:700;line-height:1;margin:10px 0 2px;font-variant-numeric:tabular-nums}
#r small{font-size:24px;font-weight:600;color:var(--mut);margin-left:4px}
#verdict{display:inline-block;font-weight:700;font-size:17px;padding:4px 14px;border-radius:20px;margin-top:6px}
.g{background:#123d27;color:var(--ok)}.m{background:#43320d;color:var(--mid)}.b{background:#4a1c19;color:var(--bad)}
.grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px;margin-top:16px}
.grid div{background:var(--bg);border-radius:10px;padding:8px 4px}
.grid b{display:block;font-size:17px;font-variant-numeric:tabular-nums}
.grid span{font-size:13px;color:var(--mut)}
.live{display:flex;align-items:center;gap:12px}
.live b{font-size:28px;font-variant-numeric:tabular-nums;min-width:110px}
.bar{flex:1;height:12px;background:var(--bg);border-radius:6px;overflow:hidden}
.bar i{display:block;height:100%;width:0;background:var(--acc);transition:width .3s}
button{font:600 16px system-ui,sans-serif;min-height:48px;border:0;border-radius:12px;padding:0 16px;background:var(--line);color:var(--ink);cursor:pointer}
button.pri{background:var(--acc);color:#fff;width:100%;font-size:18px}
button:disabled{opacity:.4}
button:focus-visible,input:focus-visible,select:focus-visible{outline:3px solid #ffd84d;outline-offset:2px}
h2{font-size:17px;margin:0 0 10px;display:flex;justify-content:space-between;align-items:center;gap:8px}
h2 select{font:15px system-ui;background:var(--bg);color:var(--ink);border:1px solid var(--line);border-radius:8px;padding:6px}
#list{list-style:none;margin:0;padding:0}
#list li:not(.empty){display:grid;grid-template-columns:44px minmax(0,1fr) auto 40px;align-items:center;gap:8px;padding:9px 0;border-top:1px solid var(--line)}
#list .n{color:var(--mut);font-variant-numeric:tabular-nums}
#list .rv{font-weight:700;font-size:18px;font-variant-numeric:tabular-nums}
#list .sub{font-size:13px;color:var(--mut)}
#list .dot{width:12px;height:12px;border-radius:50%;justify-self:end}
#list button{min-height:40px;width:40px;padding:0;background:transparent;color:var(--mut);font-size:20px}
.row{display:flex;gap:8px;margin-top:12px}.row button{flex:1}
.empty{color:var(--mut);text-align:center;padding:12px 0}
details summary{cursor:pointer;font-weight:600;font-size:17px;min-height:32px}
label{display:flex;justify-content:space-between;align-items:center;gap:10px;margin:12px 0}
label span{color:var(--mut);font-size:15px}
input{font:16px system-ui;width:110px;background:var(--bg);color:var(--ink);border:1px solid var(--line);border-radius:8px;padding:10px;text-align:right}
.hint{font-size:14px;color:var(--mut);margin:4px 0 0}
#msg{color:var(--mid);font-size:15px;min-height:20px;margin-top:8px}

:root{--bg:#000;--card:#03110a;--line:#0e5c2c;--ink:#3dff86;--mut:#1fae55;--acc:#3dff86;--ok:#3dff86;--mid:#1fae55;--bad:#0a4a22}
html,body{background:#000;color:var(--ink);font:16px/1.45 monospace;letter-spacing:.02em;text-shadow:0 0 6px rgba(61,255,134,.5)}
body::before{content:"";position:fixed;inset:0;pointer-events:none;z-index:9;background:radial-gradient(ellipse at center,transparent 55%,rgba(0,0,0,.65))}
body::after{content:"";position:fixed;inset:0;pointer-events:none;z-index:10;background:repeating-linear-gradient(0deg,rgba(0,0,0,.28) 0 1px,transparent 1px 3px)}
h1,h2,summary,.pill,button,#status,#verdict,.grid span,label span{text-transform:uppercase;letter-spacing:.07em}
h1{font-size:18px}
.card{background:var(--card);border:1px solid var(--line);border-radius:3px;box-shadow:inset 0 0 22px rgba(61,255,134,.07)}
.pill{background:transparent;border:1px solid var(--line);border-radius:2px;font-size:13px}
.pill.on{color:var(--ink);border-color:var(--ink)}
.pill.off{background:var(--ink);color:#000;text-shadow:none;animation:blink 1s steps(2) infinite}
#r{font-weight:400;text-shadow:0 0 16px rgba(61,255,134,.75)}
#r small{color:var(--mut);font-weight:400}
#verdict{border-radius:2px;font-weight:400}
.g{background:transparent;border:1px solid var(--ink);color:var(--ink)}
.m{background:transparent;border:1px dashed var(--mut);color:var(--mut)}
.b{background:var(--ink);color:#000;text-shadow:none;animation:blink 1s steps(2) infinite}
.grid div{background:#000;border:1px solid var(--line);border-radius:2px}
.grid b{font-weight:400}
.bar{background:#000;border:1px solid var(--line);border-radius:0}
.bar i{background:repeating-linear-gradient(90deg,var(--ink) 0 9px,transparent 9px 12px)}
button{font:16px monospace;background:transparent;color:var(--ink);border:1px solid var(--ink);border-radius:2px;text-shadow:inherit}
button.pri{background:var(--ink);color:#000;text-shadow:none}
button:active{background:var(--mut);color:#000}
button:focus-visible,input:focus-visible,select:focus-visible{outline:2px dashed var(--ink)}
h2 select,input{font-family:monospace;background:#000;color:var(--ink);border:1px solid var(--line);border-radius:2px}
#list li:not(.empty){border-top:1px dashed var(--line)}
#list .rv{font-weight:400}
#list .dot{border:1px solid var(--ink);border-radius:1px}
#list button{border:0}
#msg{color:var(--ink)}
.net{position:sticky;top:0;z-index:5;display:flex;align-items:center;justify-content:space-between;gap:10px;background:#000;border:1px solid var(--ink);padding:10px 12px;margin-bottom:12px;text-transform:uppercase}
.net[hidden]{display:none}
.net span::after{content:"_";animation:blink 1s steps(2) infinite}
html{background:radial-gradient(ellipse at 50% 35%,#0c2e15 0%,#041208 60%,#010502 100%) fixed}
body{background:transparent}
main{padding-bottom:96px}
.card{background:transparent;border:0;border-top:2px solid var(--ink);border-radius:0;box-shadow:none;position:relative;padding:18px 14px 14px;margin:0 0 18px}
.card::before,.card::after{content:"";position:absolute;top:-2px;width:2px;height:22px;background:var(--ink);box-shadow:0 0 6px rgba(61,255,134,.6)}
.card::before{left:0}.card::after{right:0}
.top{display:grid;grid-template-columns:auto 1fr 1fr;gap:10px;align-items:end;margin:6px 0 20px}
.top h1{font-size:24px;margin:0;padding:0 6px 2px;text-shadow:0 0 10px rgba(61,255,134,.8)}
.box{border-top:2px solid var(--ink);border-right:2px solid var(--ink);padding:4px 8px 6px;display:flex;justify-content:space-between;align-items:center;gap:6px;font-size:14px;text-transform:uppercase}
.box .k{color:var(--mut)}.box b{font-weight:400}
.top .pill{border:0;padding:0;font-size:13px}
#tabs{position:fixed;left:0;right:0;bottom:0;z-index:8;display:flex;align-items:center;gap:6px;padding:10px 12px max(12px,env(safe-area-inset-bottom));background:linear-gradient(transparent,#010502 35%);border-bottom:0}
#tabs::before{content:"";position:absolute;left:12px;right:12px;bottom:calc(max(12px,env(safe-area-inset-bottom)) + 52px);height:0}
#tabs i{flex:1 1 12px;height:2px;background:var(--ink);box-shadow:0 0 6px rgba(61,255,134,.6)}
#tabs button{flex:0 1 auto;border:0;min-height:44px;padding:0 6px;font-size:17px;color:var(--mut);background:transparent}
#tabs button.on{color:#000;background:var(--ink);text-shadow:none}
@keyframes blink{50%{opacity:.3}}
@media (prefers-reduced-motion:reduce){*{animation:none!important}}
</style>
<script>
(()=>{let id=0;const wait={};
window.__br=(i,code,body)=>{const w=wait[i];if(!w)return;delete wait[i];clearTimeout(w.t);
  if(!code)return w.no(new Error('нет связи'));
  w.ok({ok:code<400,status:code,json:()=>Promise.resolve(JSON.parse(body||'{}'))})};
const real=window.fetch.bind(window);
window.fetch=(url,opt={})=>{
  if(typeof url!=='string'||!url.startsWith('/')||!window.Android)return real(url,opt);
  return new Promise((ok,no)=>{const i=++id;
    wait[i]={ok,no,t:setTimeout(()=>{delete wait[i];no(new Error('timeout'))},7000)};
    Android.request(i,url,opt.method||'GET')})};
const say={search:'Подключаюсь к сети IR-Tester',lost:'Связь с платой потеряна',
  fail:'Плата не найдена. Включена? Рядом?',old:'Android ниже 10: подключитесь к IR-Tester вручную'};
window.onNet=s=>{const $=x=>document.getElementById(x);
  $('net').hidden=s=='on';$('netmsg').textContent=say[s]||s;
  $('netbtn').hidden=!(s=='fail'||s=='lost');$('wifibtn').hidden=s!='old'};
})();
</script>

</head>
<body>
<main>
<div id="net" class="net"><span id="netmsg">Подключаюсь к сети IR-Tester</span>
<button id="netbtn" hidden onclick="Android.reconnect()">Повторить</button>
<button id="wifibtn" hidden onclick="Android.wifiSettings()">Wi-Fi</button></div>
<header class="top"><h1 id="tabname">Тест</h1><div class="box"><span class="pill" id="conn">…</span></div><div class="box"><b id="clock">--:--</b></div></header>

<section class="card" id="big">
<div id="status">Поставьте банку на магниты</div>
<div id="r">—<small>мОм</small></div>
<div id="verdict" hidden></div>
<div class="grid">
<div><b id="v0">—</b><span>V0, В</span></div>
<div><b id="v1">—</b><span>V1, В</span></div>
<div><b id="dr">—</b><span>просадка, мВ</span></div>
<div><b id="cur">—</b><span>ток, А</span></div>
</div>
<div id="msg"></div>
</section>

<section class="card">
<div class="live"><b id="lv">— В</b><div class="bar"><i id="lb"></i></div></div>
<p class="hint">Напряжение на контактах сейчас</p>
<div class="row"><button class="pri" id="again">Повторить тест</button></div>
</section>

<section class="card">
<h2>Протестированные банки <select id="sort" aria-label="Сортировка"><option value="n">по порядку</option><option value="r">по R</option></select></h2>
<ul id="list"></ul>
<div class="row"><button id="copy">Копировать CSV</button><button id="clear">Очистить</button></div>
</section>

<section class="card">
<details>
<summary>Калибровка и пороги</summary>
<label><span>Мультиметр на банке показывает, В</span><input id="meas" type="number" step="0.001" inputmode="decimal" placeholder="4.120"></label>
<button id="calv">Подогнать по мультиметру</button>
<p class="hint">Поставьте банку, померьте её мультиметром и введите число: множитель CAL_V пересчитается сам.</p>
<label><span>Шкала A0, В (330 кОм → 6.49)</span><input id="fs" type="number" step="0.01" inputmode="decimal"></label>
<label><span>CAL_V</span><input id="calV" type="number" step="0.0001" inputmode="decimal"></label>
<label><span>R нагрузки, Ом</span><input id="rLoad" type="number" step="0.001" inputmode="decimal"></label>
<button id="save">Сохранить в плату</button>
<label><span>Звук при замере</span><input id="snd" type="checkbox" style="width:28px;height:28px;accent-color:var(--acc)"></label>
<label><span>Хорошая, если R меньше, мОм</span><input id="tg" type="number" inputmode="numeric"></label>
<label><span>Плохая, если R больше, мОм</span><input id="tb" type="number" inputmode="numeric"></label>
</details>
</section>
</main>

<script>
{
const $=id=>document.getElementById(id);
const demo=location.search.includes('demo');
const ls={get(k,d){try{return JSON.parse(localStorage.getItem(k))??d}catch(e){return d}},set(k,v){try{localStorage.setItem(k,JSON.stringify(v))}catch(e){}}};
let hist=ls.get('irHist',[]),seen=ls.get('irSeen',''),th=ls.get('irTh',{g:80,b:150}),cfgShown=false,busy=false;
$('tg').value=th.g;$('tb').value=th.b;$('sort').value=ls.get('irSort','n');

const cls=r=>r<th.g?'g':r<=th.b?'m':'b';
const word={g:'Хорошая',m:'Средняя',b:'Плохая'};
const col={g:'var(--ok)',m:'var(--mid)',b:'var(--bad)'};
const f=(x,d)=>Number.isFinite(x)?x.toFixed(d):'—';

/* demo device for preview without the board */
let D={b:7,v:0,bat:0,busy:0,shots:3,n:0,code:0,v0:0,v1:0,i:0,r:0,rs:[0,0,0],fs:6.49,calV:1,rLoad:2.75,t:0};
function demoState(){D.t++;const ph=D.t%40;
  if(ph<8){D.v=0.05;D.bat=0}else{D.bat=2;D.v=3.9+Math.random()*.01;
  D.busy=ph>=10&&ph<13?ph-9:0;if(ph==13){D.n++;D.v0=3.85+Math.random()*.3;const r=0.04+Math.random()*.16;D.i=D.v0/(D.rLoad+r);D.v1=D.v0-D.i*r;D.r=r*1000;const bad=Math.random()<.3;D.rs=[D.r,D.r*(bad?2:1.02),D.r*1.01];D.code=bad?4:0}}
  return Promise.resolve({...D});}
async function api(p,opt){
  if(demo){if(p.startsWith('/api/state'))return demoState();return {...D}}
  const c=new AbortController(),t=setTimeout(()=>c.abort(),3000);
  try{const r=await fetch(p,{cache:'no-store',signal:c.signal,...opt});return await r.json()}finally{clearTimeout(t)}
}

function render(){
  const s=$('sort').value,arr=[...hist];
  if(s=='r')arr.sort((a,b)=>a.r-b.r);else arr.reverse();
  $('list').innerHTML=arr.length?arr.map(h=>{const c=cls(h.r);
    return `<li><span class="n">#${h.k}</span><span><span class="rv">${f(h.r,0)} мОм</span><br><span class="sub">${f(h.v0,3)} В · ${h.t}${h.w?' · проверьте контакт':''}</span></span><span class="dot" style="background:${col[c]}"></span><button data-k="${h.k}" aria-label="Удалить #${h.k}">×</button></li>`}).join('')
    :'<li class="empty">Пока пусто. Каждая проверенная банка появится здесь.</li>';
}
function showResult(st){
  const c=cls(st.r);
  $('r').innerHTML=`${f(st.r,0)}<small>мОм</small>`;
  const v=$('verdict');v.hidden=false;v.className=c;v.textContent=word[c];
  $('v0').textContent=f(st.v0,3);$('v1').textContent=f(st.v1,3);
  $('dr').textContent=f((st.v0-st.v1)*1000,0);$('cur').textContent=f(st.i,2);
}
/* звук: короткие сигналы без файлов (Web Audio) */
let AC=null,lastBusy=0;
function audio(){try{AC=AC||new (window.AudioContext||window.webkitAudioContext)();if(AC.state==='suspended')AC.resume()}catch(e){}return AC}
function beep(seq){if(!ls.get('irSnd',true))return;const a=audio();if(!a)return;let t=a.currentTime+.02;
  for(const [fr,d] of seq){const o=a.createOscillator(),g=a.createGain();o.type='square';o.frequency.value=fr;
    g.gain.setValueAtTime(.0001,t);g.gain.exponentialRampToValueAtTime(.18,t+.01);g.gain.exponentialRampToValueAtTime(.0001,t+d);
    o.connect(g);g.connect(a.destination);o.start(t);o.stop(t+d+.03);t+=d+.06}}
const tones={g:[[1320,.08],[1760,.16]],m:[[990,.22]],b:[[260,.18],[200,.3]],warn:[[700,.1],[470,.1],[700,.1],[470,.14]],shot:[[2400,.025]]};
const buzz={g:120,m:[120,80,120],b:[300,120,300],warn:[80,60,80,60,80]};
addEventListener('pointerdown',audio,{once:true});
$('snd').checked=ls.get('irSnd',true);$('snd').onchange=()=>{ls.set('irSnd',$('snd').checked);if($('snd').checked)beep(tones.g)};
const errs={5:'Банку сняли во время замера, результат не записан',1:'Банка разряжена ниже 2.8 В, тест не делаю',2:'Напряжение выше 4.35 В: проверьте резистор на A0 и калибровку',3:'Просадки нет: нагрузка не включилась. Проверьте транзистор и провода'};

async function poll(){
  try{
    const st=await api('/api/state');
    $('conn').textContent='на связи';$('conn').className='pill on';
    $('lv').textContent=f(st.v,3)+' В';$('lb').style.width=Math.min(100,Math.max(0,(st.v-2.5)/1.7*100))+'%';
    $('status').textContent=st.busy?`Измеряю ${st.busy} из ${st.shots||3}…`:st.bat==2?'Банка стоит':st.bat==1?'Банка на месте, сейчас измерю…':'Поставьте банку на магниты';
    if(!cfgShown){$('fs').value=st.fs;$('calV').value=st.calV;$('rLoad').value=st.rLoad;cfgShown=true}
    if(st.busy&&st.busy!==lastBusy)beep(tones.shot);lastBusy=st.busy||0;
    const key=st.b+'-'+st.n;
    if(st.n>0&&key!==seen){
      seen=key;ls.set('irSeen',seen);
      if(st.code==0||st.code==4){showResult(st);
        const rs=(st.rs||[]).map(x=>f(x,0)).join(' · ');
        $('msg').textContent=st.code==4?`Замеры разошлись (${rs} мОм). Показан наименьший. Проверьте контакт магнитов с банкой`:rs?`Замеры: ${rs} мОм`:'';
        const k=(hist.reduce((m,h)=>Math.max(m,h.k),0))+1,d=new Date();
        hist.push({k,r:st.r,v0:st.v0,v1:st.v1,i:st.i,rs:st.rs,w:st.code==4,t:d.toLocaleTimeString('ru',{hour:'2-digit',minute:'2-digit'}),d:d.toLocaleDateString('ru')});
        ls.set('irHist',hist);render();
        const kind=st.code==4?'warn':cls(st.r);beep(tones[kind]);if(navigator.vibrate)navigator.vibrate(buzz[kind]);
      }else $('msg').textContent=errs[st.code]||'Ошибка измерения';
    }
  }catch(e){$('conn').textContent='нет связи';$('conn').className='pill off'}
  setTimeout(poll,demo?250:500);
}

$('again').onclick=async()=>{const b=$('again');b.disabled=true;$('status').textContent='Измеряю…';try{const r=await api('/api/test',{method:'POST'});if(r.wait)$('msg').textContent='Резистор остывает, подождите пару секунд'}catch(e){}setTimeout(()=>b.disabled=false,2500)};
$('sort').onchange=()=>{ls.set('irSort',$('sort').value);render()};
$('list').onclick=e=>{const b=e.target.closest('button');if(!b)return;hist=hist.filter(h=>h.k!=b.dataset.k);ls.set('irHist',hist);render()};
$('clear').onclick=()=>{const b=$('clear');if(!hist.length)return;
  if(b.dataset.arm){clearTimeout(+b.dataset.arm);delete b.dataset.arm;hist=[];ls.set('irHist',hist);render();b.textContent='Очищено';setTimeout(()=>b.textContent='Очистить',1500);return}
  b.textContent='Точно? Ещё раз';b.dataset.arm=setTimeout(()=>{delete b.dataset.arm;b.textContent='Очистить'},3000)};
$('copy').onclick=async()=>{const csv='n;R_mOhm;R1;R2;R3;contact_warn;V0;V1;I;date;time\n'+hist.map(h=>[h.k,f(h.r,1),...[0,1,2].map(j=>f((h.rs||[])[j],1)),h.w?1:0,f(h.v0,4),f(h.v1,4),f(h.i,3),h.d,h.t].join(';')).join('\n');
  try{if(window.Android&&Android.copy)Android.copy(csv);else await navigator.clipboard.writeText(csv);$('copy').textContent='Скопировано'}catch(e){prompt('Скопируйте:',csv)}setTimeout(()=>$('copy').textContent='Копировать CSV',1500)};
const thSave=()=>{th={g:+$('tg').value||80,b:+$('tb').value||150};ls.set('irTh',th);render()};
$('tg').onchange=thSave;$('tb').onchange=thSave;
async function sendCal(q){try{const st=await api('/api/cal?'+q,{method:'POST'});$('fs').value=st.fs;$('calV').value=st.calV;$('rLoad').value=st.rLoad;$('msg').textContent='Сохранено в плату'}catch(e){$('msg').textContent='Не удалось сохранить'}}
$('save').onclick=()=>sendCal(`fs=${+$('fs').value}&calV=${+$('calV').value}&rLoad=${+$('rLoad').value}`);
$('calv').onclick=()=>{const m=+$('meas').value;if(!(m>2&&m<4.5)){$('msg').textContent='Введите напряжение банки с мультиметра, например 4.12';return}sendCal('meas='+m)};

render();poll();
}
</script>
<nav id="tabs"></nav>
<script>
(()=>{const cards=[...document.querySelectorAll('main>section.card')],map=[0,0,0,1],
  names=['Тест','Настройка'],nav=document.getElementById('tabs');
cards.forEach((c,i)=>c.dataset.tab=map[i]);
const det=document.querySelector('main details');if(det)det.open=true;
nav.innerHTML=names.map((n,i)=>`<button data-t="${i}">${n}</button>`).join('<i></i>');
function go(t){t=String(t);cards.forEach(c=>c.hidden=c.dataset.tab!==t);
  nav.querySelectorAll('button').forEach(b=>b.classList.toggle('on',b.dataset.t===t));
  document.getElementById('tabname').textContent=names[t];
  try{localStorage.setItem('irTab',t)}catch(e){}scrollTo(0,0)}
nav.onclick=e=>{const b=e.target.closest('button');if(b)go(b.dataset.t)};
let t0=0;try{t0=localStorage.getItem('irTab')||0}catch(e){}if(!names[t0])t0=0;go(t0);
const clk=()=>{document.getElementById('clock').textContent=new Date().toLocaleTimeString('ru',{hour:'2-digit',minute:'2-digit',second:'2-digit'})};
clk();setInterval(clk,1000);
})();
</script>
</body>
</html>
)PAGE";
