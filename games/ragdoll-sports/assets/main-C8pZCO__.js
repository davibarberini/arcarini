const __vite__mapDeps=(i,m=__vite__mapDeps,d=(m.f||(m.f=["./live-BzvzHbxV.js","./motion-Buvi7q3K.js","./synth-KEx9bjxu.js","./client-N85MwQYp.js","./src-wKaFzVYl.js","./src-nhV8juqd.js","./protocol-Bl1NlCIz.js","./aim-DL9fh2u1.js","./match-CgFE9ViO.js","./replays-D31SjgF1.js","./store-CFXlTkIi.js","./input-TdY06O31.js","./preload-helper-DclECHGd.js","./live-CTiaAxMQ.js","./protocol-DksBjDvS.js","./bout-sxZwd6Us.js","./replays-Dbov8wwh.js","./input-D1JYgovh.js","./live-BpsN7NmJ.js","./protocol-DyiT8UAD.js","./duel-BSUW0Qna.js","./replays-zCsjO_5_.js","./input-BuymjyeA.js","./video-Bq01pD3S.js","./rolldown-runtime-XKyaHtl9.js","./highlight-edit-DdUnGzRL.js"])))=>i.map(i=>d[i]);
import{r as e,t}from"./synth-KEx9bjxu.js";import{a as n,d as r,f as i,h as a,k as o,p as s}from"./client-N85MwQYp.js";import{o as c,r as l,s as u}from"./highlight-edit-DdUnGzRL.js";import{n as d,o as f,r as p,t as m}from"./src-wKaFzVYl.js";import{d as h,f as ee,i as te,l as ne,m as re,o as ie}from"./src-nhV8juqd.js";import{r as ae,t as oe}from"./protocol-DyiT8UAD.js";import{r as se,t as ce}from"./protocol-DksBjDvS.js";import{t as le}from"./protocol-Bl1NlCIz.js";import{t as ue}from"./preload-helper-DclECHGd.js";function de(e){switch(e){case 1:return`Final`;case 2:return`Semifinal`;case 4:return`Quartas`;case 8:return`Oitavas`;default:return`Rodada de ${e*2}`}}function fe(e){let t=2;for(;t<e;)t*=2;return t}function pe(e){let t=e.matches.find(t=>t.round===e.rounds-1);if(!t||t.winner===null)return{champion:null,runnerUp:null,semifinalists:[]};let n=t.sides[t.winner],r=t.sides[+(t.winner===0)],i=[];if(e.rounds>=2)for(let t of e.matches){if(t.round!==e.rounds-2||t.winner===null)continue;let n=t.sides[+(t.winner===0)];n&&i.push(n)}return{champion:n,runnerUp:r,semifinalists:i}}var me=`ragdoll-torneio-archive`,he=1,g=`meta`,_=`clips`;function ge(e){return new Promise((t,n)=>{e.onsuccess=()=>t(e.result),e.onerror=()=>n(e.error)})}function _e(){return new Promise((e,t)=>{let n=indexedDB.open(me,he);n.onupgradeneeded=()=>{let e=n.result;e.objectStoreNames.contains(g)||e.createObjectStore(g,{keyPath:`key`}),e.objectStoreNames.contains(_)||e.createObjectStore(_,{keyPath:`key`})},n.onsuccess=()=>e(n.result),n.onerror=()=>t(n.error)})}var ve=class{dbPromise=null;db(){return this.dbPromise??=_e()}async list(){return(await ge((await this.db()).transaction(g,`readonly`).objectStore(g).getAll())).sort((e,t)=>t.finishedAt-e.finishedAt)}async load(e){let t=(await this.db()).transaction([g,_],`readonly`),n=await ge(t.objectStore(g).get(e));if(!n)return null;let r=await ge(t.objectStore(_).get(e)),i={};for(let[e,t]of Object.entries(r?.payloads??{}))i[e]={...t,...t.short!==void 0&&{short:p(t.short)},...t.long!==void 0&&{long:p(t.long)}};return{...n,payloads:i}}async save(e,t){let n=await this.db(),r=(await this.list()).filter(t=>t.key!==e.key);r.unshift(e);let i=r.slice(3);await new Promise((r,a)=>{let o=n.transaction([g,_],`readwrite`),s=o.objectStore(g),c=o.objectStore(_);s.put(e),c.put({key:e.key,payloads:t});for(let e of i)s.delete(e.key),c.delete(e.key);o.oncomplete=()=>r(),o.onerror=()=>a(o.error)})}async remove(e){let t=await this.db();await new Promise((n,r)=>{let i=t.transaction([g,_],`readwrite`);i.objectStore(g).delete(e),i.objectStore(_).delete(e),i.oncomplete=()=>n(),i.onerror=()=>r(i.error)})}},v=(e,t,n)=>`<svg class="ico ${e}" viewBox="${t}" aria-hidden="true" focusable="false">${n}</svg>`,ye=(e=!1)=>v(e?`ico-trophy-lg`:`ico-trophy`,`0 0 48 48`,`
      <path d="M12 13H6c0 8 4 12 9 12" fill="none" stroke="#1b1a24" stroke-width="3.6" stroke-linecap="round" stroke-linejoin="round"/>
      <path d="M36 13h6c0 8-4 12-9 12" fill="none" stroke="#1b1a24" stroke-width="3.6" stroke-linecap="round" stroke-linejoin="round"/>
      <path d="M12 9h24v10c0 7.5-5.2 12-12 12s-12-4.5-12-12V9z" fill="#ffd147" stroke="#1b1a24" stroke-width="3.4" stroke-linejoin="round"/>
      <rect x="16.5" y="13" width="4" height="10" rx="2" fill="#fffaf0"/>
      <rect x="20.5" y="31" width="7" height="6" fill="#ffd147" stroke="#1b1a24" stroke-width="3.2" stroke-linejoin="round"/>
      <rect x="13" y="37" width="22" height="6" rx="2.5" fill="#1b1a24"/>
      <rect x="16.5" y="39" width="15" height="2" rx="1" fill="#ffd147"/>
    `),be=e=>v(`ico-medal`,`0 0 24 24`,`
      <path d="M8 2h8l-2 7h-4L8 2z" fill="${e===2?`#2f6fde`:`#e63946`}" stroke="#1b1a24" stroke-width="2" stroke-linejoin="round"/>
      <circle cx="12" cy="15" r="6.5" fill="${e===2?`#dce3ee`:`#e8a263`}" stroke="#1b1a24" stroke-width="2.2"/>
      <text x="12" y="18" text-anchor="middle" font-size="8.5" font-weight="900" fill="#1b1a24" font-family="ui-rounded, system-ui, sans-serif">${e}</text>
    `),xe=()=>v(`ico-hl`,`0 0 28 28`,`
      <rect x="3" y="5" width="22" height="18" rx="4" fill="#ffd147" stroke="#1b1a24" stroke-width="2.6" stroke-linejoin="round"/>
      <path d="M3 10.5h22" stroke="#1b1a24" stroke-width="2.4"/>
      <path d="M9 5l-2.5 5.5M16 5l-2.5 5.5M23 5l-2.5 5.5" stroke="#1b1a24" stroke-width="2.2" stroke-linecap="round"/>
      <polygon points="12,13.5 19,17 12,20.5" fill="#1b1a24"/>
    `),Se=()=>v(`ico-sm`,`0 0 20 20`,`<polygon points="5,3.5 16.5,10 5,16.5" fill="currentColor" stroke="currentColor" stroke-width="1.6" stroke-linejoin="round"/>`),Ce=()=>v(`ico-sm`,`0 0 20 20`,`
      <path d="M10 3v9.5M6.2 9.2L10 13l3.8-3.8" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"/>
      <path d="M4 15.8h12" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"/>
    `),y=(e=!1)=>v(`ico-sm`,`0 0 20 20`,`<path d="M10 16.8S3 12.4 3 7.3A3.8 3.8 0 0 1 10 5a3.8 3.8 0 0 1 7 2.3c0 5.1-7 9.5-7 9.5z" fill="${e?`currentColor`:`none`}" stroke="currentColor" stroke-width="2.2" stroke-linejoin="round"/>`),we=()=>v(`ico-sm`,`0 0 20 20`,`
      <circle cx="10" cy="10" r="7.2" fill="none" stroke="currentColor" stroke-width="2.2"/>
      <path d="M10 6v4.3l2.8 1.6" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"/>
    `),Te=()=>v(`ico-xs`,`0 0 20 20`,`
      <path d="M2.2 10s3-5 7.8-5 7.8 5 7.8 5-3 5-7.8 5-7.8-5-7.8-5z" fill="none" stroke="currentColor" stroke-width="2.1" stroke-linejoin="round"/>
      <circle cx="10" cy="10" r="2.4" fill="currentColor"/>
    `),Ee=()=>v(`ico-sm`,`0 0 20 20`,`<path d="M4.2 10.4l3.8 3.8 7.8-8.2" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round"/>`),De=()=>v(`ico-hl`,`0 0 28 28`,`<polygon points="14,3 17.4,10 25,11 19.5,16.4 20.8,24 14,20.3 7.2,24 8.5,16.4 3,11 10.6,10" fill="#ffd147" stroke="#1b1a24" stroke-width="2.4" stroke-linejoin="round"/>`),Oe=()=>v(`ico-award`,`0 0 24 24`,`<polygon points="13.5,2.5 5.5,13 11.5,13 10.5,21.5 18.5,11 12.5,11" fill="#ffd147" stroke="#1b1a24" stroke-width="2.2" stroke-linejoin="round"/>`),ke=()=>v(`ico-award`,`0 0 24 24`,`<path d="M12.5 2.5C14 6.5 18 8.3 18 13.5a6 6 0 1 1-12 0c0-2.7 1.4-5 3-6.5.2 2 1.2 3 2.2 3-.6-2.5-.2-5 1.3-7.5z" fill="#e63946" stroke="#1b1a24" stroke-width="2.1" stroke-linejoin="round"/>
     <path d="M12 11.5c1 1.6 2.5 2.5 2.5 4.4a2.5 2.5 0 0 1-5 0c0-1.5.9-2.8 2.5-4.4z" fill="#ffd147"/>`),Ae=()=>v(`ico-award`,`0 0 24 24`,`<path d="M12 3l7.5 3v5.5c0 4.8-3.2 8.2-7.5 9.8-4.3-1.6-7.5-5-7.5-9.8V6L12 3z" fill="#2f6fde" stroke="#1b1a24" stroke-width="2.2" stroke-linejoin="round"/>
     <path d="M9 12l2.2 2.2 4-4.2" fill="none" stroke="#fffaf0" stroke-width="2.3" stroke-linecap="round" stroke-linejoin="round"/>`),je=()=>v(`ico-sm`,`0 0 20 20`,`<path d="M6.5 15.5l-2.8-2.8a1.6 1.6 0 0 1 2.2-2.2l1.1 1.1V6.5a1.3 1.3 0 0 1 2.6 0v3.3l1.1-3.4a1.3 1.3 0 0 1 2.5.8l-1 3.4 1.3-2a1.3 1.3 0 0 1 2.2 1.4l-2.6 4.4a4.2 4.2 0 0 1-6.6 1.1z" fill="#ffd147" stroke="#1b1a24" stroke-width="1.8" stroke-linejoin="round"/>
     <path d="M4.5 4l1.5 1.5M9.5 2.2v2M14.5 3.6l-1 1.7" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"/>`),Me=()=>v(`ico-sm`,`0 0 20 20`,`<path d="M3.5 8.2h3.2l7.8-4v11.6l-7.8-4H3.5a1 1 0 0 1-1-1V9.2a1 1 0 0 1 1-1z" fill="#e63946" stroke="#1b1a24" stroke-width="1.9" stroke-linejoin="round"/>
     <path d="M6.4 12v3.6a1.1 1.1 0 0 0 2.2 0V12.6" fill="none" stroke="#1b1a24" stroke-width="1.9" stroke-linecap="round"/>
     <path d="M16.5 7.5a3.2 3.2 0 0 1 0 5" fill="none" stroke="currentColor" stroke-width="1.9" stroke-linecap="round"/>`),Ne=()=>v(`ico-sm`,`0 0 20 20`,`<polygon points="10,2 12.2,7.2 18,7.6 13.5,11.2 15,17 10,13.7 5,17 6.5,11.2 2,7.6 7.8,7.2" fill="#ffd147" stroke="#1b1a24" stroke-width="1.8" stroke-linejoin="round"/>`),Pe=1/120,Fe={1:{main:`#ffd147`,dark:`#c28b00`,light:`#fff2b0`},2:{main:`#2f6fde`,dark:`#1d448f`,light:`#9cc0ff`},3:{main:`#e63946`,dark:`#9e1c27`,light:`#ff9ea6`}},Ie={1:`#ffd147`,2:`#dce3ee`,3:`#e8a263`},Le=class{world=new ee({gravity:h(0,-18)});rigs=[];acc=0;time=0;constructor(e){let t=new Map;for(let n of e)t.has(n.place)||t.set(n.place,n);let r=[{place:2,x:-1.75,h:.72},{place:1,x:0,h:1.08},{place:3,x:1.75,h:.48}],i=1.56;this.world.createBody({type:`static`,position:h(0,-.5)}).createFixture({shape:new ne(12,.5),friction:.95});for(let e of r){let r=t.get(e.place);if(!r)continue;this.world.createBody({type:`static`,position:h(e.x,e.h/2)}).createFixture({shape:new ne(i/2,e.h/2),friction:.95});let a=Fe[e.place],o=r.members.length?r.members.slice(0,2):[{look:null,seed:e.place*17}],c=o.map((t,r)=>{let i=o.length===1?0:r===0?-.34:.34,c=e.x+i,l=e.place===2?1:e.place===3?-1:r===0?1:-1;return{player:new te(this.world,{x:c,y:e.h,facing:l,tuning:{jumpSpeed:e.place===1?3.5:2.3}}),skin:s(a,n(t.seed+e.place*997),t.look),homeX:c,phase:e.place*1.1+r*.65}});this.rigs.push({place:e.place,name:r.name,slotX:e.x,topY:e.h,width:i,color:Ie[e.place],dolls:c})}for(let e=0;e<80;e++)this.stepPhysics();for(let e of this.rigs)if(e.place===1)for(let t of e.dolls)t.player.play(ie)}update(e){for(this.time+=e,this.acc=Math.min(this.acc+e,Pe*16);this.acc>=Pe;)this.acc-=Pe,this.stepPhysics()}stepPhysics(){for(let e of this.rigs)for(let t of e.dolls){let n=t.homeX-t.player.position.x;if(t.player.input.move=Math.abs(n)>.08?Math.sign(n)*Math.min(.45,Math.abs(n)*1.8):0,e.place===1){let e=(this.time+t.phase)%1.35;t.player.input.jump=e<.14,t.player.actionName||t.player.play(ie)}else{let e=(this.time+t.phase)%2.6;t.player.input.jump=e<.08}t.player.lookAt={x:0,y:2.2},t.player.step(Pe)}this.world.step(Pe,8,3)}draw(e,t,n,r,i,a={}){if(e.save(),e.beginPath(),e.rect(t,n,r,i),e.clip(),a.confetti!==!1){let o=[`#ffd147`,`#2f6fde`,`#e63946`,`#1f9d55`,`#fffaf0`],s=a.compact?22:40;for(let c=0;c<s;c++){let s=t+((c*197+13)%100/100*r+Math.sin(this.time*2.2+c)*20+r)%r,l=n+(c*61%100/100*i+this.time*i*(.2+c%5*.04))%(i+30)-15,u=Math.max(5,Math.round(i*(a.compact?.032:.017)));e.save(),e.translate(s,l),e.rotate(this.time*(2+c%4)+c),e.fillStyle=o[c%o.length],e.strokeStyle=`#1b1a24`,e.lineWidth=Math.max(1.5,u*.16),e.fillRect(-u/2,-u*.35,u,u*.7),e.strokeRect(-u/2,-u*.35,u,u*.7),e.restore()}}let o=a.compact?3.55:4.25,s=Math.min(r/5.6,i/o),c=t+r/2,l=n+i-Math.max(14,i*(a.compact?.07:.13));e.fillStyle=a.compact?`rgba(27,26,36,0.16)`:`rgba(12,9,24,0.45)`,e.beginPath(),e.ellipse(c,l+s*.04,s*2.75,s*.15,0,0,Math.PI*2),e.fill();let u=[...this.rigs].sort((e,t)=>t.place-e.place),d=Math.max(2.5,s*.055);for(let t of u){let n=c+(t.slotX-t.width/2)*s,r=l-t.topY*s,i=t.width*s,a=t.topY*s,o=Math.max(6,s*.1);e.fillStyle=`#1b1a24`,e.beginPath(),e.roundRect(n+d,r+d*.7,i,a,[o,o,0,0]),e.fill(),e.fillStyle=t.color,e.strokeStyle=`#1b1a24`,e.lineWidth=d,e.beginPath(),e.roundRect(n,r,i,a,[o,o,0,0]),e.fill(),e.stroke(),e.textAlign=`center`,e.textBaseline=`middle`;let u=Math.max(10,Math.round(s*.165));e.font=`900 ${u}px ui-rounded, "SF Pro Rounded", system-ui, sans-serif`;let f=t.name.length>14?`${t.name.slice(0,13)}…`:t.name,p=Math.min(i-d*2,e.measureText(f).width+u*1),m=u*1.38,h=l-m*.56-d*.5,ee=Math.max(10,h-m/2-r),te=Math.max(11,Math.min(Math.round(s*(t.place===1?.38:.26)),Math.round(ee*.72)));e.fillStyle=`#1b1a24`,e.font=`900 ${te}px ui-rounded, "SF Pro Rounded", system-ui, sans-serif`,e.fillText(String(t.place),c+t.slotX*s,r+ee*.54),e.font=`900 ${u}px ui-rounded, "SF Pro Rounded", system-ui, sans-serif`,e.fillStyle=`#fffaf0`,e.strokeStyle=`#1b1a24`,e.lineWidth=Math.max(2,d*.65),e.beginPath(),e.roundRect(c+t.slotX*s-p/2,h-m/2,p,m,m/2),e.fill(),e.stroke(),e.fillStyle=`#1b1a24`,e.fillText(f,c+t.slotX*s,h+1)}e.save(),e.translate(c,l),e.scale(s,-s);for(let t of u)for(let n of t.dolls){let r=(this.time*1e3+n.phase*700)%3400<120;re(e,n.player.snapshot(),n.skin,{mood:t.place===1?`happy`:`neutral`,blink:r})}if(e.restore(),a.title){let o=Math.max(16,Math.round(i*.062)),s=()=>e.font=`900 ${o}px ui-rounded, "SF Pro Rounded", system-ui, sans-serif`;s(),o=Math.min(o,Math.floor(o*r*.92/e.measureText(a.title).width)),s(),e.textAlign=`center`,e.textBaseline=`middle`,e.lineJoin=`round`,e.lineWidth=Math.max(5,Math.round(o*.2)),e.strokeStyle=`#1b1a24`,e.strokeText(a.title,t+r/2,n+i*.11),e.fillStyle=`#ffd147`,e.fillText(a.title,t+r/2,n+i*.11)}e.restore()}},Re={praia:`Praia`,portais:`Portais`,lua:`Lua`},ze={facil:`Fácil`,normal:`Normal`,dificil:`Difícil`},b=[{id:`volei`,name:`Vôlei`,subtitle:`1×1 ou duplas · praia, portais ou lua`,accent:`#2f6fde`,accentDark:`#1d4da3`,back:`#5fb3e8`,defaults:{teamSize:1,arena:`praia`,points:7,level:`normal`},fields:[{key:`teamSize`,label:`Formato`,values:[{value:1,label:`1 × 1`},{value:2,label:`Duplas`}]},{key:`arena`,label:`Mapa`,values:[{value:`praia`,label:`Praia`},{value:`portais`,label:`Portais`},{value:`lua`,label:`Lua`}]},{key:`points`,label:`Pontos`,values:[{value:7,label:`7`},{value:11,label:`11`},{value:15,label:`15`}]},{key:`level`,label:`CPU`,values:[{value:`facil`,label:`Fácil`},{value:`normal`,label:`Normal`},{value:`dificil`,label:`Difícil`}]}],teamSize:e=>e.teamSize===2?2:1,summarize:e=>{let t=e;return`${t.teamSize===2?`Duplas`:`1 × 1`} · ${Re[t.arena??`praia`]??`Praia`} · ${t.points??7} pts · CPU ${ze[t.level??`normal`]??`Normal`}`},parse:e=>le.parseOptions(e),loadLive:()=>ue(()=>import(`./live-BzvzHbxV.js`),__vite__mapDeps([0,1,2,3,4,5,6,7,8,9,10,11,12]),import.meta.url)},{id:`boxe`,name:`Boxe`,subtitle:`1×1 no ringue até o nocaute`,accent:`#e63946`,accentDark:`#a61c28`,back:`#1f1629`,defaults:{rounds:2,level:`normal`},fields:[{key:`rounds`,label:`Luta`,values:se.map(e=>({value:e,label:e===1?`1 round`:`Melhor de ${e*2-1}`}))},{key:`level`,label:`CPU`,values:[{value:`facil`,label:`Fácil`},{value:`normal`,label:`Normal`},{value:`dificil`,label:`Difícil`}]}],teamSize:()=>1,summarize:e=>{let t=e,n=t.rounds??2;return`${n===1?`1 round`:`Melhor de ${n*2-1}`} · CPU ${ze[t.level??`normal`]??`Normal`}`},parse:e=>ce.parseOptions(e),loadLive:()=>ue(()=>import(`./live-CTiaAxMQ.js`),__vite__mapDeps([13,2,3,1,4,5,14,15,16,10,17,12]),import.meta.url)},{id:`basquete`,name:`Basquete`,subtitle:`1×1 de rua · enterradas, dribles e tocos`,accent:`#f2457c`,accentDark:`#b81e52`,back:`#2b2350`,defaults:{points:7,level:`normal`},fields:[{key:`points`,label:`Pontos`,values:ae.map(e=>({value:e,label:String(e)}))},{key:`level`,label:`CPU`,values:[{value:`facil`,label:`Fácil`},{value:`normal`,label:`Normal`},{value:`dificil`,label:`Difícil`}]}],teamSize:()=>1,summarize:e=>{let t=e;return`${t.points??7} pts · CPU ${ze[t.level??`normal`]??`Normal`}`},parse:e=>oe.parseOptions(e),loadLive:()=>ue(()=>import(`./live-BpsN7NmJ.js`),__vite__mapDeps([18,1,2,3,4,5,19,7,20,21,10,22,12]),import.meta.url)}];function x(e){return b.find(t=>t.id===e)??b[0]}var Be=`#241b3d`,Ve=`ragdoll-torneio:opts`,He=`ragdoll-torneio:hl-tracks`,Ue=new Map;function We(e){if(qe)return qe;let t=`${e.code}:${e.finishedAt??`active`}`,n=Ue.get(t);if(n)return n;let r={};try{let e=JSON.parse(localStorage.getItem(He)??`{}`);e&&typeof e==`object`&&(r=e)}catch{}let i=r[t];if(i&&c.some(e=>e.id===i)){let e=i;return Ue.set(t,e),e}let a=u();Ue.set(t,a);try{r[t]=a;let e=Object.keys(r);if(e.length>20)for(let t of e.slice(0,e.length-20))delete r[t];localStorage.setItem(He,JSON.stringify(r))}catch{}return a}var Ge=new URLSearchParams(location.search),Ke=Ge.get(`musica`),qe=Ke&&c.some(e=>e.id===Ke)?Ke:null,Je=(Ge.get(`codigo`)??Ge.get(`sala`)??``).toUpperCase().replace(/[^A-Z0-9]/g,``).slice(0,4),S=document.getElementById(`game`),C=document.getElementById(`ui`),Ye=new e;Ye.attach(window);var w=new t(1),T=Ge.has(`mudo`);T&&w.toggleMute();var Xe=new ve,E=[];function D(e){return e.replace(/[&<>"']/g,e=>({"&":`&amp;`,"<":`&lt;`,">":`&gt;`,'"':`&quot;`,"'":`&#39;`})[e])}function Ze(e){let t=new Date(e),n=e=>String(e).padStart(2,`0`);return`${n(t.getDate())}/${n(t.getMonth()+1)} ${n(t.getHours())}h${n(t.getMinutes())}`}function Qe(e){let t=Math.max(0,Math.ceil(e/1e3)),n=Math.floor(t/60),r=t%60;return`${n}:${String(r).padStart(2,`0`)}`}function $e(){let e=Object.fromEntries(b.map(e=>[e.id,{...e.defaults}])),t=b[0].id;try{let n=JSON.parse(localStorage.getItem(Ve)??`null`);if(n&&typeof n==`object`){typeof n.sportId==`string`&&b.some(e=>e.id===n.sportId)&&(t=n.sportId);for(let t of b){let r=t.parse(n.optionsBySport?.[t.id]);r&&(e[t.id]=r)}}}catch{}return{sportId:t,optionsBySport:e}}function et(){try{localStorage.setItem(Ve,JSON.stringify({sportId:A,optionsBySport:nt}))}catch{}}var tt=$e(),O=i(),k=Je,A=tt.sportId,nt=tt.optionsBySport,j=``,rt=!1,it=0,M=null,N=performance.now(),at=null,P=null,F=null,ot=0,st=0,I=new Map,ct=new Map,L=new Set,lt=new Map,R=null,z=null,ut=0,B=null,dt=``,ft=``,pt=null,mt=``,ht=0;function gt(e){let t=lt.get(e);return t||(t=x(e).loadLive(),lt.set(e,t)),t}C.innerHTML=`
  <div class="t-shell" id="t-shell"></div>
  <div class="stage-hud" id="stage-hud" hidden></div>
  <div class="cheer-feed" id="cheer-feed"></div>
  <div class="match-end-modal" id="match-end" hidden></div>
  <div class="match-end-modal" id="clips-modal" hidden></div>
  <div class="match-end-modal" id="dl-modal" hidden></div>
  <div class="t-lost" id="t-lost" hidden>Conexão caiu, tentando voltar…</div>
  <div class="t-toast" id="t-toast" hidden></div>
  <div class="wipe" id="t-wipe"></div>
`;var V=document.getElementById(`t-shell`),H=document.getElementById(`stage-hud`),_t=document.getElementById(`cheer-feed`),vt=document.getElementById(`match-end`),U=document.getElementById(`clips-modal`),W=document.getElementById(`dl-modal`),yt=document.getElementById(`t-lost`),bt=document.getElementById(`t-toast`),xt=document.getElementById(`t-wipe`);S.hidden=!0;var St=document.documentElement,Ct=()=>St.classList.contains(`touch`);matchMedia(`(pointer: coarse)`).matches&&St.classList.add(`touch`),addEventListener(`pointerdown`,e=>e.pointerType===`touch`&&St.classList.add(`touch`),!0),addEventListener(`keydown`,e=>!(e.target instanceof HTMLInputElement)&&St.classList.remove(`touch`),!0);var wt=new WeakMap,Tt=new Map,Et=[`.bracket-board`,`.entrant-list`,`.clips-list`,`.hud-bar`],Dt=!1;function G(e,t){if(Tt.delete(e),wt.get(e)===t)return;if(Dt){Tt.set(e,t);return}let n=Et.map(t=>e.querySelector(t)).map(e=>[e?.scrollLeft??0,e?.scrollTop??0]);e.innerHTML=t,wt.set(e,t),Et.forEach((t,r)=>e.querySelector(t)?.scrollTo(n[r][0],n[r][1]))}addEventListener(`pointerdown`,e=>Dt=e.target instanceof Element&&!!e.target.closest(`#ui button, #ui a`),!0);for(let e of[`pointerup`,`pointercancel`,`blur`])addEventListener(e,()=>{Dt=!1,Tt.size&&setTimeout(()=>{for(let[e,t]of[...Tt])G(e,t);M?.bracket&&yn(M)})},!0);var Ot=null,kt=0;function At(){Ct()&&!document.hidden&&(z||B?.exporting||X.active&&!P)?!Ot&&`wakeLock`in navigator&&performance.now()>kt&&(kt=performance.now()+1e4,navigator.wakeLock.request(`screen`).then(e=>{Ot=e,e.addEventListener(`release`,()=>{Ot===e&&(Ot=null),kt=0})}).catch(()=>{})):(Ot?.release(),Ot=null)}function K(e){bt.textContent=e,bt.hidden=!1,clearTimeout(it),it=window.setTimeout(()=>{bt.hidden=!0},2400)}function jt(e,t=Be){xt.style.setProperty(`--wipe`,t),xt.classList.remove(`in`),xt.offsetWidth,xt.classList.add(`in`),setTimeout(()=>location.assign(e),240)}function Mt(e){return M?.clips.find(t=>t.id===e)}function Nt(e){let t=M?.highlights.indexOf(e)??-1;return t>=0?t+1:0}function Pt(){return!P&&(M?.phase===`running`||M?.phase===`voting`)}async function Ft(e,t){let n=I.get(e),r=t===`long`?n?.long??(P?n?.short:void 0):n?.short;if(n&&r)return{sportId:n.sportId,bundle:{clip:r,seed:n.seed,seats:n.seats}};if(!X.active||P)return null;let i=`${e}:${t}`,a=await new Promise(n=>{let r=ct.get(i)??[];r.push(n),ct.set(i,r),r.length===1&&X.send({t:`getClip`,clipId:e,size:t}),window.setTimeout(()=>{let e=ct.get(i);if(!e)return;let t=e.indexOf(n);t>=0&&(e.splice(t,1),e.length===0&&ct.delete(i),n(null))},6e3)});if(!a)return null;let o=I.get(e)??{sportId:a.sportId,seed:a.seed,seats:a.seats};return t===`long`?o.long=a.clip:o.short=a.clip,I.set(e,o),M?.phase===`finished`&&Ht(),{sportId:a.sportId,bundle:{clip:a.clip,seed:a.seed,seats:a.seats}}}function It(e){if(!e.bracket)return[];let t=pe(e.bracket),n=(t,n)=>{if(!n)return null;let r=e.entrants.find(e=>e.id===n);if(!r)return null;let i=r.members.map((t,n)=>({look:e.participants.find(e=>e.id===t)?.look??null,seed:(r.seed+1)*131+n*37}));return{place:t,name:r.name,members:i}},r=[],i=n(1,t.champion),a=n(2,t.runnerUp),o=n(3,t.semifinalists[0]??null);return i&&r.push(i),a&&r.push(a),o&&r.push(o),r}function Lt(e){switch(e){case`heart`:return y(!0);case`bolt`:return Oe();case`fire`:return ke();case`shield`:return Ae();default:return ye(!1)}}var Rt={clap:{text:`Palmas!`,icon:je},cheer:{text:`VAI!`,icon:Me},wow:{text:`UAU!`,icon:Ne}};function zt(e){if(!F||F.seat>=0)return;let t=performance.now();t-ht<1100||(ht=t,X.send({t:`cheer`,kind:e}))}function Bt(e){if(!F||F.streamId!==e.streamId)return;F.live?.cheer?.(e.kind);let t=Rt[e.kind],n=document.createElement(`div`);for(n.className=`cheer-bubble ${e.kind}`,n.innerHTML=`${t.icon()} <span>${D(e.from)} · ${t.text}</span>`,_t.append(n);_t.children.length>5;)_t.firstElementChild?.remove();window.setTimeout(()=>n.remove(),1950)}async function Vt(e,t){if(!M||e.length===0)return null;let n=M,r=x(n.sportId),i=[];for(let n=0;n<e.length;n++){let r=e[n],a=Mt(r);if(!a)continue;let o=await Ft(r,t.size);if(!o)continue;let s=await gt(o.sportId),c=x(o.sportId),l=Nt(r)||n+1;i.push(s.makeHighlightEntry(o.bundle,{rank:l,sportName:c.name,accent:c.accent,roundName:a.roundName,sideNames:a.sideNames,score:a.score,summary:a.summary,likes:a.likes}))}if(i.length===0)return null;let a=n.bracket?.championId??null,o=a?Q(n,a):i[0].sideNames[0],s=t.fullPackage?It(n):[];return{title:i.length>1?`TOP ${i.length}`:`DESTAQUE`,subtitle:`TORNEIO DE ${r.name.toUpperCase()} · CAMPEÃO: ${o.toUpperCase()}`,championName:o,sportName:r.name,sportId:n.sportId,accent:r.accent,accentDark:r.accentDark,cinematic:t.cinematic,musicTrack:We(n),entries:i,fullPackage:t.fullPackage,createOutroScene:s.length?()=>new Le(s):void 0}}async function Ht(){if(!M||M.phase!==`finished`||P)return;let e=M.finishedAt??Date.now(),t=`${M.code}:${e}`,n=M.bracket?.championId??null,r=n?Q(M,n):`Campeão`,i={};for(let[e,t]of I)i[e]=t;try{await Xe.save({key:t,code:M.code,finishedAt:e,sportId:M.sportId,championName:r,state:M},i),E=await Xe.list()}catch{}}async function Ut(e,t){let n=`${e.code}:${e.finishedAt??0}:${e.highlights.join(`,`)}`;if(n!==dt){dt=n,await Ht();for(let t of e.highlights){if(!X.active||M?.code!==e.code)return;await Ft(t,`short`)}await Ht()}t&&e.highlights.length>0&&ft!==n&&!F&&!z&&(ft=n,Qt(e.highlights,!0,`short`,!0,null))}function Wt(){return Promise.resolve()}async function Gt(){await Wt();try{E=await Xe.list()}catch{E=[]}M||F||z||Z()}function Kt(){T=!T,w.muted!==T&&w.toggleMute(),F?.live?.setMuted(T),z?.player.setMuted(T),K(T?`Som desligado`:`Som ligado`),F&&$(),qt()}function qt(){for(let e of C.querySelectorAll(`[data-act="mute"]`))e.textContent=T?`Som: off`:`Som: on`}function Jt(e){if(!Pt()){K(`A votação já foi encerrada`);return}let t=Mt(e);t&&(X.send({t:`likeClip`,clipId:e}),K(t.liked?`Curtida removida`:`Lance curtido!`))}async function Yt(e,t){let n=`${e}:${t}`;if(L.has(n)){K(t===`long`?`Esse replay longo já está salvo`:`Esse replay já está salvo`);return}let r=await Ft(e,t);if(!r)K(`Clipe indisponível no momento`);else{try{await(await gt(r.sportId)).saveClip(r.bundle),L.add(n),K(t===`long`?`Replay longo (15 s) salvo nos Replays!`:`Jogada salva nos seus Replays!`)}catch{K(`Não deu para salvar o replay neste navegador`)}F&&($(),F.endInfo&&wn()),R&&nn()}}function Xt(){if(!F||!M)return;let e=M.clips.filter(e=>e.matchId===F.matchId);return e[e.length-1]}function Zt(){if(!z)return;let e=H.querySelector(`.cine-exit`);e&&(e.classList.add(`awake`),clearTimeout(ut),ut=window.setTimeout(()=>e.classList.remove(`awake`),1800))}function q(e=!0){if(!z)return;clearTimeout(ut);let t=z.fromMatchModal;z.player.destroy(),z=null,St.classList.remove(`reel`),F||(S.hidden=!0,H.hidden=!0,V.hidden=!1,w.music(`menu`),dn=!0,Z(),e&&t&&(R=t,nn()))}async function Qt(e,t,n,r,i){if(!(F||e.length===0))try{let a=await Vt(e,{cinematic:t,size:n,fullPackage:r});if(!a){K(`Este lance não está disponível.`);return}if(F)return;z&&z.player.destroy(),R=null,U.hidden=!0,B=null,W.hidden=!0,V.hidden=!0,S.hidden=!1,St.classList.add(`reel`),w.music(null),z={player:new l(a,T),fromMatchModal:i},H.hidden=!1,G(H,`<button type="button" class="t-btn small cine-exit" data-act="close-replay"><span>Sair<span class="for-keys"> (Esc)</span></span></button>`),Zt()}catch(e){console.error(`Erro ao reproduzir highlights`,e),q(!1),K(`Não deu para reproduzir o vídeo.`)}}function $t(e,t=``,n=!0){B={kind:e,clipId:t,cinematic:n,size:`short`,exporting:!1,progress:0},J()}function J(){if(!B||!M){W.hidden=!0;return}let e=B,t=e.kind===`single`?Mt(e.clipId):null,n=e.kind===`highlights`?`Baixar Top ${M.highlights.length} Highlights (MP4)`:`Baixar jogada (MP4)`,r=e.kind===`highlights`?`Compilado completo em 1080p pronto para compartilhar com os amigos.`:t?`${t.roundName} · ${t.sideNames[0]} × ${t.sideNames[1]} (${t.score[0]} × ${t.score[1]})`:`Escolha o estilo do vídeo.`;W.hidden=!1,e.ready?G(W,`
      <div class="t-card dl-card">
        <h2>Vídeo pronto!</h2>
        <p class="sub">${D(r)}</p>
        <button type="button" class="t-btn primary" data-act="share-mp4">Compartilhar</button>
        <button type="button" class="t-btn" data-act="save-mp4">${Ce()} Salvar arquivo</button>
        <button type="button" class="t-btn small ghost" data-act="close-dl">Fechar</button>
      </div>
    `):G(W,`
    <div class="t-card dl-card">
      <h2>${D(n)}</h2>
      <p class="sub">${D(r)}</p>

      <div class="t-opts">
        <label>Edição</label>
        <div class="t-seg">
          <button type="button" data-dl-cine="1" aria-pressed="${e.cinematic}" ${e.exporting?`disabled`:``}>Cinematográfico</button>
          <button type="button" data-dl-cine="0" aria-pressed="${!e.cinematic}" ${e.exporting?`disabled`:``}>Normal</button>
        </div>
      </div>

      ${e.exporting?`
            <div>
              <div class="dl-label" style="font-size:13px;font-weight:800;margin-bottom:6px">Renderizando MP4… ${Math.round(e.progress*100)}%</div>
              <div class="dl-progress"><i style="width:${Math.round(e.progress*100)}%"></i></div>
            </div>`:``}

      <div class="t-row spread">
        <button type="button" class="t-btn small ghost" data-act="close-dl" ${e.exporting?`disabled`:``}>Cancelar</button>
        <button type="button" class="t-btn primary" data-act="run-dl" ${e.exporting?`disabled`:``}>
          ${Ce()} ${e.exporting?`Renderizando…`:`Baixar MP4 (${e.cinematic?`Cinematográfico`:`Normal`})`}
        </button>
      </div>
    </div>
  `)}function en(e){let t=URL.createObjectURL(e),n=document.createElement(`a`);n.href=t,n.download=e.name,n.click(),setTimeout(()=>URL.revokeObjectURL(t),6e4),K(`Vídeo MP4 pronto!`)}async function tn(){if(!B||B.exporting||!M)return;B.exporting=!0,B.progress=0,J();let{kind:e,clipId:t,cinematic:n,size:r}=B,i=e===`highlights`?M.highlights:[t];try{let t=await Vt(i,{cinematic:n,size:e===`highlights`?`short`:r,fullPackage:e===`highlights`});if(!t){K(`Clipe indisponível para baixar.`),B.exporting=!1,J();return}let{exportHighlightReelMp4:a}=await ue(async()=>{let{exportHighlightReelMp4:e}=await import(`./video-Bq01pD3S.js`);return{exportHighlightReelMp4:e}},__vite__mapDeps([23,24,25,1]),import.meta.url),o=await a(t,e=>{if(!B)return;B.progress=e;let t=W.querySelector(`.dl-progress i`),n=W.querySelector(`.dl-label`);t&&(t.style.width=`${Math.round(e*100)}%`),n&&(n.textContent=`Renderizando MP4… ${Math.round(e*100)}%`)});if(!o)K(`Este navegador não gera MP4. Tente Chrome, Edge ou Safari atual.`);else{let t=n?`cinematografico`:`normal`,r=e===`highlights`?`ragdoll-highlights-${M.sportId}-${M.code}`:`ragdoll-lance-${M.sportId}-${M.code}`,i=new File([o],`${r}-${t}.mp4`,{type:`video/mp4`});if(B&&Ct()&&navigator.canShare?.({files:[i]})){B.exporting=!1,B.ready=i,J();return}en(i),B=null,J();return}}catch(e){console.error(`Exportar MP4 torneio`,e),K(`Não deu para gerar o vídeo`)}B&&(B.exporting=!1,J())}function nn(){if(!R||!M){U.hidden=!0;return}let e=M.clips.filter(e=>e.matchId===R);if(e.length===0){R=null,U.hidden=!0;return}let t=e[0],n=`${t.roundName} · ${t.sideNames[0]} × ${t.sideNames[1]}`;U.hidden=!1,G(U,`
    <div class="t-card clips-card">
      <header>
        <div>
          <h2>Lances · ${D(n)}</h2>
          <p class="sub">Curta os melhores lances para o Top ${M.highlightCount??10} Highlights, reveja ou baixe em MP4.</p>
        </div>
        <button type="button" class="t-btn small ghost" data-act="close-clips">Fechar</button>
      </header>
      <div class="clips-list">
        ${e.map((e,t)=>{let n=L.has(`${e.id}:short`),r=!P||!!I.get(e.id)?.short;return`
              <div class="clip-row t${e.team}">
                <div class="clip-info">
                  <strong>#${t+1} · ${e.score[0]} × ${e.score[1]}</strong>
                  <small>${D(e.summary)}</small>
                </div>
                <div class="clip-actions">
                  ${Pt()?`<button type="button" class="t-btn small like ${e.liked?`liked`:``}" data-act="like-clip" data-cid="${D(e.id)}">${y(e.liked)} ${e.likes}</button>`:e.likes>0?`<span class="t-pill" style="background:#ffe7ea;color:#b31926">${y(!0)} ${e.likes}</span>`:``}
                  <button type="button" class="t-btn small primary" data-act="play-clip" data-cid="${D(e.id)}" ${r?``:`disabled title="Disponível nos Highlights"`}>${Se()} Ver</button>
                  <button type="button" class="t-btn small ${n?`saved`:`gold`}" data-act="save-clip" data-cid="${D(e.id)}" data-size="short" ${r?``:`disabled`}>${n?`${Ee()} Salvo`:`Salvar`}</button>
                  <button type="button" class="t-btn small ghost" data-act="open-dl" data-cid="${D(e.id)}" ${r?``:`disabled`}>${Ce()} MP4</button>
                </div>
              </div>`}).join(``)}
      </div>
    </div>
  `)}function Y(){clearTimeout(st),st=0,ot++,F?.live?.destroy(),F=null,_t.innerHTML=``,S.hidden=!0,H.hidden=!0,vt.hidden=!0,V.hidden=!1,w.music(`menu`),dn=!0,Z()}function rn(e){q(!1),R=null,U.hidden=!0,B=null,W.hidden=!0,clearTimeout(st),st=0,F?.live?.destroy();let t=++ot,n=x(e.sportId);document.documentElement.style.setProperty(`--accent`,n.accent),document.documentElement.style.setProperty(`--accent-dark`,n.accentDark);let r={matchId:e.matchId,streamId:e.streamId,sportId:e.sportId,seat:e.seat,roundName:e.roundName,sideNames:e.sideNames,live:null,queue:[],endInfo:null,endShownAt:0,replaying:!1};F=r,V.hidden=!0,S.hidden=!1,H.hidden=!1,vt.hidden=!0,w.music(null),$(),gt(e.sportId).then(({live:n})=>{if(t!==ot||F!==r)return;let i=n({canvas:S,kb:Ye,options:e.options,seed:e.seed,seat:e.seat,seats:e.seats,muted:T,send:e=>X.send(e),onReplay:e=>{t===ot&&F===r&&(r.replaying=e,$())}});i.unlockAudio(),r.live=i;for(let e of r.queue)i.receive(e);r.queue.length=0})}var X=new m({state:e=>{let t=M?.phase;P=null,M=e,N=performance.now(),j=``,e.phase===`lobby`&&t!==`lobby`&&(I.clear(),L.clear(),dt=``,ft=``,R=null,U.hidden=!0,q(!1));let n=x(e.sportId);if(document.documentElement.style.setProperty(`--accent`,n.accent),document.documentElement.style.setProperty(`--accent-dark`,n.accentDark),e.phase===`finished`){let n=t===`voting`||t===`running`;n&&F&&Y(),Ut(e,n)}F&&!F.endInfo&&e.playingMatchId!==F.matchId&&e.watchingMatchId!==F.matchId?Y():F?($(),F.endInfo&&wn()):z||(Z(),R&&nn())},matchBegin:e=>{rn(e)},matchEnd:e=>{F&&F.streamId===e.streamId&&(F.endInfo=e,F.endShownAt=performance.now(),$(),window.setTimeout(()=>{F&&F.streamId===e.streamId&&wn()},1100),st=window.setTimeout(()=>{F&&F.streamId===e.streamId&&F.endInfo&&(F.seat<0&&X.send({t:`watch`,matchId:null}),Y())},6e3))},clipData:e=>{let t=I.get(e.clipId)??{sportId:e.sportId,seed:e.seed,seats:e.seats};e.size===`long`?t.long=e.clip:t.short=e.clip,I.set(e.clipId,t);let n=`${e.clipId}:${e.size}`,r=ct.get(n);if(r){ct.delete(n);for(let t of r)t(e)}},crowdCheer:e=>{Bt(e)},snapshot:(e,t)=>{F&&F.streamId===e&&(F.live?F.live.receive(t):F.queue.push(t))},error:e=>{j=e,F?Y():Z()},retrying:e=>{rt=e,yt.hidden=!e}});function an(){let e=document.getElementById(`name-input`);e&&(O=e.value);let t=f(O);return O.trim()&&a(t),t}function on(){w.unlock(),w.click(),j=``;let e=an();X.create(e,r(),A,nt[A])}function sn(e){w.unlock(),w.click();let t=document.getElementById(`code-input`);t&&(k=t.value);let n=k.trim().toUpperCase();if(n.length!==4){j=`Digite o código de 4 letras do torneio.`,Z();return}j=``;let i=an();X.join(i,r(),n,e)}async function cn(e){let t=await Xe.load(e);if(!t){K(`Não deu para abrir esse torneio.`);return}X.leave(),I.clear();for(let[e,n]of Object.entries(t.payloads))I.set(e,n);P=e,M=t.state,N=performance.now();let n=x(t.sportId);document.documentElement.style.setProperty(`--accent`,n.accent),document.documentElement.style.setProperty(`--accent-dark`,n.accentDark),Z()}var ln=e=>`share`in navigator?`<span class="for-keys">${e}</span><span class="for-touch">Convidar</span>`:e;async function un(e){let t=`${location.origin}${location.pathname}?codigo=${e}`;if(Ct()&&`share`in navigator)await navigator.share({title:`Torneio Ragdoll`,text:`Entre no meu torneio: código ${e}`,url:t}).catch(()=>{});else try{await navigator.clipboard.writeText(t),K(`Link do torneio copiado!`)}catch{K(`Código: ${e}`)}}var dn=!1;function Z(){if(F||z)return;dn&&(xn=``),dn=!1;let e=M?M.phase===`lobby`?`lobby`:`bracket`:`entry`;e!==at&&(at=e,V.scrollTop=0),M?M.phase===`lobby`?mn(M):Cn(M):fn()}function fn(){let e=x(A);document.documentElement.style.setProperty(`--accent`,e.accent),document.documentElement.style.setProperty(`--accent-dark`,e.accentDark);let t=nt[A],n=`../atleta/?volta=torneio${k?`&codigo=${encodeURIComponent(k)}`:``}`;G(V,`
    <div class="t-wrap narrow">
      <div class="t-hero">
        <h1><span class="g">TORNEIO</span> RAGDOLL</h1>
        <p>chave mata-mata com amigos · uma partida por vez, todo mundo assiste · top 10 highlights</p>
      </div>
      <div class="t-card">
        <div class="t-identity">
          <label class="t-field">
            Seu nome
            <input id="name-input" maxlength="12" placeholder="Jogador" value="${D(O)}" autocomplete="nickname" enterkeyhint="done" />
          </label>
          <a class="t-btn ghost" href="${n}" data-nav="athlete">Meu atleta</a>
          <button class="t-btn ghost" data-act="mute">${T?`Som: off`:`Som: on`}</button>
        </div>

        <div class="t-entry-grid ${Je?`invited`:``}">
          <section class="t-section">
            <h2>Criar torneio</h2>
            <p class="sub">Escolha o esporte e convide seus amigos pelo código.</p>
            <div class="sport-grid">
              ${b.map(e=>`
                  <button type="button" class="sport-pick" data-draft-sport="${e.id}" aria-pressed="${e.id===A}" style="--sport-accent:${e.accent}">
                    <b>${D(e.name)}</b>
                    <small>${D(e.subtitle)}</small>
                  </button>`).join(``)}
            </div>
            <div class="t-opts">
              ${e.fields.map(e=>`
                    <label>${D(e.label)}</label>
                    <div class="t-seg">
                      ${e.values.map(n=>`<button type="button" data-draft-opt="${e.key}" data-val="${D(String(n.value))}" aria-pressed="${String(t[e.key])===String(n.value)}">${D(n.label)}</button>`).join(``)}
                    </div>`).join(``)}
            </div>
            <button type="button" class="t-btn primary" data-act="create">Criar torneio</button>
          </section>

          <section class="t-section">
            <h2>Entrar com código</h2>
            <p class="sub">Já criaram o torneio? Digite as 4 letras para entrar na chave, assistir ou revisitar.</p>
            <label class="t-field">
              Código do torneio
              <input id="code-input" class="code-input" maxlength="4" placeholder="ABCD" value="${D(k)}" autocomplete="off" autocapitalize="characters" enterkeyhint="go" spellcheck="false" />
            </label>
            <button type="button" class="t-btn gold" data-act="join">Entrar no torneio</button>
            <button type="button" class="t-btn small ghost" data-act="join-spec">Entrar só para assistir</button>
            ${j?`<p class="t-notice" role="alert">${D(j)}</p>`:`<p class="t-notice"></p>`}
          </section>
        </div>

        ${E.length>0?`
              <div class="recent-box">
                <h3>Torneios recentes (últimos ${E.length})</h3>
                <div class="recent-list">
                  ${E.map(e=>{let t=x(e.sportId);return`
                        <div class="recent-item">
                          <div>
                            <strong style="display:flex;align-items:center;gap:6px">${ye(!1)} ${D(e.championName)} · ${D(t.name)} (${D(e.code)})</strong>
                            <small>${Ze(e.finishedAt)} · ${e.state.highlights.length} highlights para rever e baixar MP4</small>
                          </div>
                          <div class="t-row" style="gap:6px">
                            <button type="button" class="t-btn small primary" data-act="open-archive" data-key="${D(e.key)}">Revisitar</button>
                            <button type="button" class="t-btn small ghost" data-act="del-archive" data-key="${D(e.key)}" title="Apagar do histórico">×</button>
                          </div>
                        </div>`}).join(``)}
                </div>
              </div>`:``}

        <div class="t-row spread" style="margin-top:18px">
          <a class="t-btn small ghost" href="../" data-nav="home">← Voltar aos esportes</a>
        </div>
      </div>
    </div>
  `)}function pn(e){if(e<2)return`Adicione mais gente ou uma CPU (mínimo 2)`;let t=fe(e),n=t-e;return`Chave de ${t} · começa na ${de(t/2)}${n>0?` · ${n} ${n===1?`folga`:`folgas`}`:``}`}function mn(e){let t=e.participants.find(t=>t.id===e.you),n=!!t?.host,r=x(e.sportId),i=e.options??{},a=e.participants.filter(e=>e.role===`spectator`),o=n&&e.entrants.length>=2,s=e.teamSize===2;G(V,`
    <div class="t-wrap">
      <div class="t-topbar">
        <div class="title">
          <h1>Sala do Torneio</h1>
          <span class="t-pill sport">${D(r.name)}</span>
          <span class="t-pill code">${D(e.code)}</span>
        </div>
        <div class="t-row">
          <button type="button" class="t-btn small gold" data-act="copy">${ln(`Copiar convite`)}</button>
          <button type="button" class="t-btn small" data-act="mute">${T?`Som: off`:`Som: on`}</button>
          <button type="button" class="t-btn small ghost" data-act="leave">Sair</button>
        </div>
      </div>

      <div class="lobby-grid">
        <section class="t-card">
          <div class="code-hero">
            <div>
              <small>Código para os amigos entrarem</small>
              <strong>${D(e.code)}</strong>
            </div>
            <button type="button" class="t-btn small gold" data-act="copy">${ln(`Copiar link`)}</button>
          </div>

          <div class="t-row spread" style="margin-bottom:10px">
            <div>
              <strong style="font-size:18px">${s?`Duplas / Times`:`Inscritos`} (${e.entrants.length}/16)</strong>
              <div style="font-size:13px;font-weight:700;opacity:0.65">${D(pn(e.entrants.length))}</div>
            </div>
          </div>

          <div class="entrant-list">
            ${e.entrants.length===0?`<div class="spec-bar">Nenhum competidor inscrito ainda.</div>`:e.entrants.map((r,i)=>{let a=r.members.map(t=>e.participants.find(e=>e.id===t)).filter(e=>!!e),o=t?.entrantId===r.id,c=s&&a.length<e.teamSize;return`
                        <div class="entrant-item ${o?`mine`:``}">
                          <div class="entrant-head">
                            <div class="entrant-name">
                              <span class="seed-badge">#${i+1}</span>
                              <span>${D(r.name)}</span>
                            </div>
                            <div class="t-row" style="gap:6px">
                              ${s&&(o||n)?`<button type="button" class="t-btn small ghost" data-act="rename-entrant" data-id="${D(r.id)}">Renomear</button>`:``}
                              ${c&&t?.role===`player`&&!o?`<button type="button" class="t-btn small primary" data-act="join-entrant" data-id="${D(r.id)}">Entrar</button>`:``}
                              ${c&&n?`<button type="button" class="t-btn small ghost" data-act="add-bot-to" data-id="${D(r.id)}">+ CPU</button>`:``}
                            </div>
                          </div>
                          <div class="member-chips">
                            ${a.map(t=>{let r=n&&t.id!==e.you&&(t.isBot||!t.online);return`
                                  <span class="m-chip ${t.id===e.you?`you`:``} ${t.isBot?`bot`:``} ${t.online?``:`off`}">
                                    ${D(t.name)}
                                    ${t.host?`<span class="tag-mini gold">Dono</span>`:``}
                                    ${t.isBot?`<span class="tag-mini bot">CPU</span>`:``}
                                    ${t.online?``:`<span class="tag-mini off">caiu</span>`}
                                    ${r?`<button type="button" title="Remover" data-act="remove-p" data-id="${D(t.id)}">×</button>`:``}
                                  </span>`}).join(``)}
                            ${c?`<span class="m-chip off">Vaga livre (CPU se ficar vazia)</span>`:``}
                          </div>
                        </div>`}).join(``)}
          </div>

          <div class="t-row" style="margin-top:12px">
            ${n?`<button type="button" class="t-btn small" data-act="add-bot">+ Adicionar CPU</button>
                   <button type="button" class="t-btn small ghost" data-act="shuffle" ${e.entrants.length<2?`disabled`:``}>Embaralhar chave</button>`:``}
            ${s&&t?.role===`player`?`<button type="button" class="t-btn small ghost" data-act="new-entrant">Nova dupla</button>`:``}
            <button type="button" class="t-btn small ghost" data-act="toggle-role">
              ${t?.role===`spectator`?`Quero jogar`:`Só assistir`}
            </button>
          </div>

          ${a.length?`<div class="spec-bar">Espectadores (${a.length}): ${a.map(e=>D(e.name)).join(`, `)}</div>`:``}
        </section>

        <section class="t-card">
          <h2 style="margin:0 0 6px;font-size:22px;font-weight:900">Regras do campeonato</h2>
          <p style="margin:0 0 14px;font-size:13px;font-weight:700;opacity:0.65">
            ${n?`Você organiza o torneio. Ajuste as regras e comece quando todos entrarem.`:`Aguardando quem criou o torneio iniciar.`}
          </p>

          <div class="sport-grid" style="margin-bottom:14px">
            ${b.map(t=>`
                <button type="button" class="sport-pick" data-lobby-sport="${t.id}" aria-pressed="${t.id===e.sportId}" ${n?``:`disabled`} style="--sport-accent:${t.accent}">
                  <b>${D(t.name)}</b>
                  <small>${D(t.subtitle)}</small>
                </button>`).join(``)}
          </div>

          <div class="t-opts" style="margin-bottom:18px">
            ${r.fields.map(e=>`
                  <label>${D(e.label)}</label>
                  <div class="t-seg">
                    ${e.values.map(t=>`<button type="button" data-lobby-opt="${e.key}" data-val="${D(String(t.value))}" aria-pressed="${String(i[e.key])===String(t.value)}" ${n?``:`disabled`}>${D(t.label)}</button>`).join(``)}
                  </div>`).join(``)}
            <label>Highlights</label>
            <div class="t-seg">
              ${d.map(t=>`<button type="button" data-lobby-hl="${t}" aria-pressed="${(e.highlightCount??10)===t}" ${n?``:`disabled`}>Top ${t}</button>`).join(``)}
            </div>
          </div>

          ${n?`<button type="button" class="t-btn primary" style="width:100%;font-size:19px;padding:13px" data-act="start" ${o?``:`disabled`}>
                  Começar torneio!
                </button>
                ${o?``:`<p style="margin:8px 0 0;font-size:13px;font-weight:700;opacity:0.65;text-align:center">Convide amigos com o código ou clique em "+ Adicionar CPU" para testar.</p>`}`:`<div class="spec-bar" style="text-align:center">Esperando o dono iniciar o torneio…</div>`}
        </section>
      </div>
    </div>
  `)}function Q(e,t){return t?e.entrants.find(e=>e.id===t)?.name??`A definir`:`A definir`}function hn(e,t,n){let r=!!n&&(t.sides[0]===n||t.sides[1]===n),i=t.status===`live`&&!e.playingMatchId&&!P,a=performance.now()-N,o=Math.max(1,Math.ceil((t.countdownMs-a)/1e3)),s=e.clips.filter(e=>e.matchId===t.id),c=s.reduce((e,t)=>e+t.likes,0),l=`Aguardando`;t.status===`live`?l=`<span class="t-dot"></span> AO VIVO`:t.status===`ready`&&t.countdownMs>0?l=`Em <span data-cd="${t.id}">${o}</span>s`:t.status===`ready`?l=`Na fila`:t.status===`done`?l=`Encerrada`:t.status===`bye`&&(l=`Folga (BYE)`);let u=t.watchers>0?`<span class="m-status">${Te()} ${t.watchers}</span>`:c>0?`<span class="m-status" style="color:#c82834">${y(!0)} ${c}</span>`:r&&t.status!==`bye`?`VOCÊ`:``,d=n=>{let r=t.sides[n],i=r?Q(e,r):t.status===`bye`?`—`:`A definir`,a=t.status===`done`&&t.winner===n,o=t.status===`done`&&t.winner!==null&&t.winner!==n,s=t.status===`live`||t.status===`done`;return`
      <div class="m-side s${n} ${r?``:`tbd`} ${a?`win`:``} ${o?`lose`:``}">
        <span class="name">${D(i)}</span>
        ${s?`<span class="pts">${t.score[n]}</span>`:``}
      </div>`},f=e.bracket?.championId??null,p=!!f&&t.status===`done`&&t.winnerId===f;return`
    <article class="m-card ${t.status} ${r?`mine`:``} ${p?`champ-path`:``}" data-match-id="${D(t.id)}">
      <div class="m-head">
        <span class="m-status">${l}</span>
        <span>${u}</span>
      </div>
      ${d(0)}
      ${d(1)}
      ${i?`<div class="m-foot"><button type="button" class="t-btn small live" data-act="watch" data-id="${D(t.id)}">${Se()} Assistir ao vivo</button></div>`:t.status===`ready`&&r&&t.countdownMs>0?`<div class="m-foot"><button type="button" class="t-btn small gold" data-act="ready-match" data-id="${D(t.id)}">Entrar agora</button></div>`:t.status===`done`&&s.length>0?`<div class="m-foot"><button type="button" class="t-btn small ghost" data-act="open-clips" data-id="${D(t.id)}">Ver lances (${s.length})</button></div>`:``}
    </article>`}function gn(e,t){let n=performance.now()-N,r=Math.max(0,e.votingEndsInMs-n),i=e.clips.reduce((e,t)=>e+t.likes,0),a=e.highlightCount??10,o=e.bracket?.matches.find(t=>t.round===(e.bracket?.rounds??1)-1),s=o?e.clips.filter(e=>e.matchId===o.id):[];return`
    <section class="voting-card">
      <div>
        <h2>${De()} Votação dos Highlights aberta</h2>
        <p>Clique em qualquer partida da chave abaixo para rever e curtir os melhores lances. Quando encerrar, o show cinematográfico dos Top ${a} começa para todo mundo.</p>
        <div class="voting-timer">
          ${we()} Encerra em <span data-vote-cd>${Qe(r)}</span> · ${y(!0)} ${i} ${i===1?`voto`:`votos`}
        </div>
      </div>
      <div class="t-row">
        ${o&&s.length>0?`<button type="button" class="t-btn gold" data-act="open-clips" data-id="${D(o.id)}">Ver lances da Final (${s.length})</button>`:``}
        ${t?`<button type="button" class="t-btn primary" data-act="finish-tournament">Encerrar e revelar Top ${a}</button>`:`<span class="t-pill">Aguardando o dono encerrar…</span>`}
      </div>
    </section>
  `}function _n(e){let t=e.highlights.map(t=>e.clips.find(e=>e.id===t)).filter(e=>!!e);return t.length===0?``:`
    <section class="highlights-card">
      <div class="highlights-head">
        <div>
          <h2>${xe()} Top ${t.length} Highlights do Torneio</h2>
          <p>Edição sincronizada nas batidas da música, contagem regressiva #${t.length} → #1, speed-ramp e impacto no drop.</p>
        </div>
        <div class="highlights-actions">
          <button type="button" class="t-btn gold" data-act="play-all-hl">${Se()} Assistir Top ${t.length} Highlights</button>
          <button type="button" class="t-btn ghost" data-act="play-all-hl-normal">${Se()} Assistir Top ${t.length} Normal</button>
          <button type="button" class="t-btn primary" data-act="open-dl-hl">${Ce()} Baixar Highlights (MP4)</button>
        </div>
      </div>
      <div class="highlights-grid">
        ${t.map((e,t)=>`
              <div class="hl-item">
                <div class="hl-top">
                  <span class="hl-rank r${t+1}">#${t+1}</span>
                  <span class="hl-meta">${D(e.roundName)}</span>
                </div>
                <div class="hl-title">${D(e.sideNames[0])} × ${D(e.sideNames[1])} (${e.score[0]} × ${e.score[1]})</div>
                <div class="hl-sub">${D(e.summary)}</div>
                <div class="hl-actions">
                  <button type="button" class="t-btn small primary" data-act="play-hl" data-cid="${D(e.id)}">${Se()} Assistir</button>
                  <button type="button" class="t-btn small ghost" data-act="play-hl-normal" data-cid="${D(e.id)}">Normal</button>
                  ${e.likes>0?`<span class="t-pill" style="background:#ffe7ea;color:#b31926">${y(!0)} ${e.likes}</span>`:``}
                  <button type="button" class="t-btn small ghost" data-act="open-dl" data-cid="${D(e.id)}">${Ce()} MP4</button>
                </div>
              </div>`).join(``)}
      </div>
    </section>
  `}function vn(e){return!e||e.length===0?``:`
    <section class="awards-strip" aria-label="Prêmios do torneio">
      ${e.map(e=>`
            <div class="award-card">
              <div class="award-icon">${Lt(e.icon)}</div>
              <div class="award-body">
                <small>${D(e.title)}</small>
                <strong>${D(e.winner)}</strong>
                <span>${D(e.detail)}</span>
              </div>
            </div>`).join(``)}
    </section>
  `}function yn(e){let t=V.querySelector(`.bracket-canvas`),n=t?.querySelector(`.bracket-lines`);if(!t||!n||!e.bracket)return;let r=t.getBoundingClientRect(),i=e.bracket.championId,a=Math.ceil(t.scrollWidth),o=Math.ceil(t.scrollHeight);n.setAttribute(`viewBox`,`0 0 ${a} ${o}`),n.setAttribute(`width`,String(a)),n.setAttribute(`height`,String(o));let s=[],c=[];for(let n of e.bracket.matches){if(!n.nextMatchId||n.nextSide===null)continue;let e=t.querySelector(`[data-match-id="${n.id}"]`),a=t.querySelector(`[data-match-id="${n.nextMatchId}"]`);if(!e||!a)continue;let o=e.getBoundingClientRect(),l=a.getBoundingClientRect(),u=o.right-r.left,d=o.top+o.height/2-r.top,f=l.left-r.left,p=a.querySelectorAll(`.m-side`)[n.nextSide]?.getBoundingClientRect(),m=p?p.top+p.height/2-r.top:l.top+(n.nextSide===0?l.height*.35:l.height*.65)-r.top,h=(u+f)/2,ee=`M ${u.toFixed(1)} ${d.toFixed(1)} H ${h.toFixed(1)} V ${m.toFixed(1)} H ${f.toFixed(1)}`;i&&n.winnerId===i?c.push(ee):s.push(ee)}n.innerHTML=`
    ${s.map(e=>`<path d="${e}" fill="none" stroke="rgba(27,26,36,0.28)" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"/>`).join(``)}
    ${c.map(e=>`<path d="${e}" fill="none" stroke="#1b1a24" stroke-width="7" stroke-linecap="round" stroke-linejoin="round"/><path d="${e}" fill="none" stroke="#ffd147" stroke-width="3.5" stroke-linecap="round" stroke-linejoin="round"/>`).join(``)}
  `}function bn(e){let t=e.bracket?.championId;if(e.phase!==`voting`&&e.phase!==`finished`||!t){pt=null,mt=``;return}let n=`${e.code}:${t}:${e.entrants.length}`;if(mt!==n||!pt){mt=n;let t=It(e);pt=t.length?new Le(t):null}}var xn=``;function Sn(e,t){let n=e.bracket?.matches??[],r=n.filter(e=>e.status!==`done`&&e.status!==`bye`),i=r.find(e=>t&&e.sides.includes(t))??r.find(e=>e.status===`live`)??n.at(-1),a=V.querySelector(`.bracket-board`),o=i&&a?.querySelector(`[data-match-id="${i.id}"]`);Ct()&&a&&o&&xn!==i.id&&(xn=i.id,a.scrollLeft+=o.getBoundingClientRect().left-a.getBoundingClientRect().left-(a.clientWidth-o.offsetWidth)/2)}function Cn(e){let t=e.participants.find(t=>t.id===e.you),n=!!t?.host&&!P,r=x(e.sportId),i=e.bracket;if(!i)return;let a=i.matches.filter(e=>e.status===`live`),o=pe(i),s=performance.now()-N,c=e.nextMatch?Math.max(1,Math.ceil((e.nextMatch.startsInMs-s)/1e3)):0,l=[];for(let n=0;n<i.rounds;n++){let r=i.matches.filter(e=>e.round===n),a=r[0]?.roundName??`Rodada ${n+1}`;l.push(`
      <div class="bracket-col">
        <div class="bracket-col-head">${D(a)}</div>
        <div class="bracket-col-matches">
          ${r.map(n=>hn(e,n,P?null:t?.entrantId??null)).join(``)}
        </div>
      </div>`)}G(V,`
    <div class="t-wrap">
      <div class="t-topbar">
        <div class="title">
          <h1>Torneio de ${D(r.name)}</h1>
          <span class="t-pill code">${D(e.code)}</span>
          ${P?`<span class="t-pill">ARQUIVO</span>`:``}
          ${!P&&a.length?`<span class="t-pill live"><span class="t-dot"></span> ${a.length} ${a.length===1?`partida ao vivo`:`partidas ao vivo`}</span>`:``}
        </div>
        <div class="t-row">
          ${P?``:`<button type="button" class="t-btn small gold" data-act="copy">${ln(`Copiar convite`)}</button>`}
          <button type="button" class="t-btn small" data-act="mute">${T?`Som: off`:`Som: on`}</button>
          <button type="button" class="t-btn small ghost" data-act="leave">${P?`← Voltar`:`Sair`}</button>
        </div>
      </div>

      ${!P&&e.nextMatch?`
            <div class="next-banner">
              <div>
                <strong>Sua ${D(e.nextMatch.roundName)} contra ${D(e.nextMatch.opponent)} vai começar!</strong>
                <small>Entrando automaticamente em <span data-next-cd>${c}</span>s…</small>
              </div>
              <button type="button" class="t-btn primary" data-act="ready-match" data-id="${D(e.nextMatch.matchId)}">Ir agora!</button>
            </div>`:``}

      ${(e.phase===`voting`||e.phase===`finished`)&&o.champion?`
            <div class="podium-card">
              <div class="podium-left">
                <div class="podium-main">
                  ${ye(!0)}
                  <div>
                    <small>Campeão do Torneio</small>
                    <h2>${D(Q(e,o.champion))}</h2>
                    <div class="podium-places">
                      ${o.runnerUp?`<span>${be(2)} Vice: ${D(Q(e,o.runnerUp))}</span>`:``}
                      ${o.semifinalists.map(t=>`<span>${be(3)} Semi: ${D(Q(e,t))}</span>`).join(``)}
                    </div>
                  </div>
                </div>
                ${n&&e.phase===`finished`?`<div><button type="button" class="t-btn primary" data-act="back-lobby">Novo torneio</button></div>`:``}
              </div>
              <div class="podium-stage-wrap"><canvas class="podium-stage" id="podium-canvas" aria-label="Pódio dos campeões"></canvas></div>
            </div>
            ${vn(e.awards??[])}
            ${e.phase===`voting`?gn(e,n):_n(e)}`:``}

      <div class="bracket-board">
        <div class="bracket-canvas">
          <svg class="bracket-lines" aria-hidden="true"></svg>
          <div class="bracket-cols">${l.join(``)}</div>
        </div>
      </div>
    </div>
  `),bn(e),requestAnimationFrame(()=>{yn(e),Sn(e,P?null:t?.entrantId??null)})}function $(){if(!F||!M){H.hidden=!0;return}let e=F.seat<0,t=(M.bracket?.matches??[]).filter(e=>e.status===`live`&&e.id!==F?.matchId),n=performance.now()-N,r=M.nextMatch?Math.max(1,Math.ceil((M.nextMatch.startsInMs-n)/1e3)):0,i=Xt(),a=i?L.has(`${i.id}:short`):!1;H.hidden=!1,e?G(H,`
    <div class="hud-dock">
      ${M.nextMatch?`
            <div class="hud-next">
              <div class="next-banner" style="margin:0">
                <div>
                  <strong>Sua ${D(M.nextMatch.roundName)} contra ${D(M.nextMatch.opponent)}!</strong>
                  <small>Começa em <span data-next-cd>${r}</span>s</small>
                </div>
                <button type="button" class="t-btn primary small" data-act="ready-match" data-id="${D(M.nextMatch.matchId)}">Ir agora</button>
              </div>
            </div>`:``}
      <div class="hud-bar">
        ${F.replaying?`<span class="hud-chip gold">REPLAY</span>`:`<span class="hud-chip live"><span class="t-dot"></span> AO VIVO</span>`}
        <span class="hud-chip names">${D(F.roundName)} · ${D(F.sideNames[0])} × ${D(F.sideNames[1])}</span>
        <span class="cheer-group" aria-label="Torcida">
          <button type="button" class="t-btn small ghost" data-act="cheer" data-kind="clap" title="Palmas (1)">${je()}</button>
          <button type="button" class="t-btn small gold" data-act="cheer" data-kind="cheer" title="Grito da torcida (2)">${Me()}</button>
          <button type="button" class="t-btn small ghost" data-act="cheer" data-kind="wow" title="Uau! (3)">${Ne()}</button>
        </span>
        ${i?`<button type="button" class="t-btn small like ${i.liked?`liked`:``}" data-act="like-clip" data-cid="${D(i.id)}">${y(i.liked)} ${i.likes>0?i.likes:`Curtir`}</button>
               <button type="button" class="t-btn small ${a?`saved`:`gold`}" data-act="save-clip" data-cid="${D(i.id)}" data-size="short">${a?`${Ee()} Salvo`:`Salvar`}</button>`:``}
        ${t.slice(0,2).map(e=>`<button type="button" class="t-btn small gold" data-act="watch" data-id="${D(e.id)}">Ver: ${D(Q(M,e.sides[0]))} × ${D(Q(M,e.sides[1]))}</button>`).join(``)}
        <button type="button" class="t-btn small" data-act="mute">${T?`Som: off`:`Som: on`}</button>
        <button type="button" class="t-btn small" data-act="unwatch">Voltar à chave</button>
      </div>
    </div>
  `):G(H,`
      <div class="hud-tl">
        ${F.replaying?`<span class="hud-chip gold">REPLAY</span>`:``}
        <span class="hud-chip"><span>${D(F.roundName)}<span class="for-keys"> · ${D(M.code)}</span></span></span>
      </div>
      <div class="hud-tr">
        ${F.replaying&&i?`<button type="button" class="t-btn small like ${i.liked?`liked`:``}" data-act="like-clip" data-cid="${D(i.id)}">${y(i.liked)} ${i.likes>0?i.likes:`<span class="for-keys">Curtir (L)</span><span class="for-touch">Curtir</span>`}</button>
               <button type="button" class="t-btn small for-keys ${a?`saved`:`gold`}" data-act="save-clip" data-cid="${D(i.id)}" data-size="short">${a?`${Ee()} Salvo`:`Salvar (R)`}</button>
               <button type="button" class="t-btn small for-keys" data-act="skip-replay">Pular (Enter)</button>`:F.replaying?`<button type="button" class="t-btn small for-keys" data-act="skip-replay">Pular (Enter)</button>`:``}
        <button type="button" class="t-btn small" data-act="mute">${T?`Som: off`:`Som: on`}</button>
      </div>
    `)}function wn(){if(!F?.endInfo||!M){vt.hidden=!0;return}let e=F.endInfo,t=e.sideNames[e.winner],n=F.seat<0?null:F.seat<M.teamSize?0:1,r=(M.phase===`voting`||M.phase===`finished`)&&M.bracket?.championId!==null,i=`${t} venceu!`,a=r?`Votação dos Highlights aberta!`:`Partida encerrada`;n!==null&&(n===e.winner?(i=r?`Campeão!`:`Você venceu!`,a=r?`Você levou o troféu! Hora de votar nos melhores lances.`:`Você avançou para a próxima fase.`):(i=`Fim de jogo`,a=r?`Final encerrada! Você pode votar nos melhores lances.`:`Você pode acompanhar as outras partidas ao vivo na chave!`));let o=(M.bracket?.matches??[]).find(e=>e.status===`live`&&e.id!==F?.matchId),s=M.clips.filter(e=>e.matchId===F.matchId),c=s.at(-1),l=c?L.has(`${c.id}:short`):!1;vt.hidden=!1,G(vt,`
    <div class="t-card match-end-card">
      <h2 style="display:flex;align-items:center;justify-content:center;gap:8px">${r?ye(!1):``} ${D(i)}</h2>
      <p style="margin:0;font-weight:700;opacity:0.7">${D(a)}</p>
      <div class="score">${e.score[0]} × ${e.score[1]}</div>
      <p class="versus">${D(e.sideNames[0])} × ${D(e.sideNames[1])}</p>
      <div class="t-row" style="justify-content:center">
        <button type="button" class="t-btn primary" data-act="close-end">Ver chave</button>
        ${c&&Pt()?`<button type="button" class="t-btn like ${c.liked?`liked`:``}" data-act="like-clip" data-cid="${D(c.id)}">${y(c.liked)} ${c.likes>0?c.likes:`Curtir lance`}</button>`:``}
        ${c?`<button type="button" class="t-btn ${l?`saved`:`gold`}" data-act="save-clip" data-cid="${D(c.id)}" data-size="short">${l?`${Ee()} Salvo`:`Salvar lance`}</button>`:``}
        ${s.length>0?`<button type="button" class="t-btn ghost" data-act="open-end-clips" data-id="${D(F.matchId)}">Ver lances (${s.length})</button>`:``}
        ${o&&!M.nextMatch?`<button type="button" class="t-btn live" data-act="watch" data-id="${D(o.id)}">${Se()} Assistir outra</button>`:``}
      </div>
    </div>
  `)}C.addEventListener(`click`,e=>{let t=e.target?.closest(`[data-act], [data-draft-sport], [data-draft-opt], [data-lobby-sport], [data-lobby-opt], [data-lobby-hl], [data-nav], [data-dl-cine], [data-dl-size]`);if(!t)return;let n=t.dataset.nav;if(n&&t instanceof HTMLAnchorElement){let r=e;if(r.metaKey||r.ctrlKey||r.shiftKey||r.button!==0)return;r.preventDefault(),w.unlock(),w.click(),jt(t.href,n===`athlete`?`#7b5cd6`:Be);return}if(t.dataset.dlCine!==void 0&&B){w.tick(),B.cinematic=t.dataset.dlCine===`1`,J();return}if(t.dataset.dlSize&&B){w.tick(),B.size=t.dataset.dlSize===`long`?`long`:`short`,J();return}let r=t.dataset.draftSport;if(r){w.unlock(),w.tick();let e=document.getElementById(`name-input`);e&&(O=e.value);let t=document.getElementById(`code-input`);t&&(k=t.value),A=r,et(),Z();return}let i=t.dataset.draftOpt;if(i){w.unlock(),w.tick();let e=t.dataset.val??``,n=Number(e);nt[A][i]=Number.isFinite(n)&&e!==``?n:e,et(),Z();return}let a=t.dataset.lobbySport;if(a&&M){w.unlock(),w.tick();let e=x(a);X.send({t:`options`,sportId:a,options:{...e.defaults},highlightCount:M.highlightCount});return}let s=t.dataset.lobbyOpt;if(s&&M){w.unlock(),w.tick();let e=t.dataset.val??``,n=Number(e),r={...M.options??{},[s]:Number.isFinite(n)&&e!==``?n:e};X.send({t:`options`,sportId:M.sportId,options:r,highlightCount:M.highlightCount});return}let c=t.dataset.lobbyHl;if(c&&M){w.unlock(),w.tick();let e=Number(c);X.send({t:`options`,sportId:M.sportId,options:M.options,highlightCount:e});return}let l=t.dataset.act;if(l)switch(w.unlock(),l!==`mute`&&w.click(),[`start`,`ready-match`,`watch`].includes(l)&&o(),l){case`create`:on();break;case`join`:sn();break;case`join-spec`:sn(`spectator`);break;case`open-archive`:t.dataset.key&&cn(t.dataset.key);break;case`del-archive`:t.dataset.key&&Xe.remove(t.dataset.key).then(()=>Gt());break;case`copy`:M&&un(M.code);break;case`mute`:Kt();break;case`leave`:X.leave(),P=null,M=null,j=``,I.clear(),L.clear(),R=null,U.hidden=!0,B=null,W.hidden=!0,q(!1),Y(),Gt();break;case`add-bot`:X.send({t:`addBot`,entrantId:null});break;case`add-bot-to`:X.send({t:`addBot`,entrantId:t.dataset.id??null});break;case`remove-p`:t.dataset.id&&X.send({t:`removeParticipant`,participantId:t.dataset.id});break;case`shuffle`:X.send({t:`shuffle`});break;case`toggle-role`:{let e=M?.participants.find(e=>e.id===M?.you);e&&X.send({t:`setRole`,role:e.role===`spectator`?`player`:`spectator`});break}case`join-entrant`:t.dataset.id&&X.send({t:`joinEntrant`,entrantId:t.dataset.id});break;case`new-entrant`:X.send({t:`joinEntrant`,entrantId:null});break;case`rename-entrant`:{let e=t.dataset.id,n=M?.entrants.find(t=>t.id===e);if(!e||!n)break;let r=window.prompt(`Nome da dupla / time (até 18 letras):`,n.name);r&&r.trim()&&X.send({t:`renameEntrant`,entrantId:e,name:r.trim()});break}case`start`:X.send({t:`start`});break;case`finish-tournament`:X.send({t:`finish`});break;case`back-lobby`:X.send({t:`lobby`});break;case`watch`:t.dataset.id&&X.send({t:`watch`,matchId:t.dataset.id});break;case`unwatch`:X.send({t:`watch`,matchId:null}),Y();break;case`close-end`:F&&F.seat<0&&X.send({t:`watch`,matchId:null}),Y();break;case`open-end-clips`:{let e=t.dataset.id;F&&F.seat<0&&X.send({t:`watch`,matchId:null}),Y(),e&&(R=e,nn());break}case`open-clips`:t.dataset.id&&(R=t.dataset.id,nn());break;case`close-clips`:R=null,U.hidden=!0;break;case`like-clip`:t.dataset.cid&&Jt(t.dataset.cid);break;case`skip-replay`:F?.live?.skipReplay?.();break;case`cheer`:{let e=t.dataset.kind;(e===`clap`||e===`cheer`||e===`wow`)&&zt(e);break}case`save-clip`:{let e=t.dataset.cid,n=t.dataset.size===`long`?`long`:`short`;e&&Yt(e,n);break}case`play-clip`:t.dataset.cid&&Qt([t.dataset.cid],!1,`short`,!1,R);break;case`play-hl`:t.dataset.cid&&Qt([t.dataset.cid],!0,`short`,!1,null);break;case`play-hl-normal`:t.dataset.cid&&Qt([t.dataset.cid],!1,`short`,!1,null);break;case`play-all-hl`:M?.highlights.length&&Qt(M.highlights,!0,`short`,!0,null);break;case`play-all-hl-normal`:M?.highlights.length&&Qt(M.highlights,!1,`short`,!1,null);break;case`close-replay`:q(!0);break;case`open-dl`:t.dataset.cid&&$t(`single`,t.dataset.cid,!0);break;case`open-dl-hl`:M?.highlights.length&&$t(`highlights`,``,!0);break;case`close-dl`:B=null,J();break;case`share-mp4`:B?.ready&&navigator.share({files:[B.ready]}).catch(()=>{});break;case`save-mp4`:B?.ready&&en(B.ready);break;case`run-dl`:tn();break;case`ready-match`:t.dataset.id&&X.send({t:`readyMatch`,matchId:t.dataset.id})}}),C.addEventListener(`input`,e=>{let t=e.target;t&&(t.id===`name-input`&&(O=t.value,a(O)),t.id===`code-input`&&(k=t.value.toUpperCase()))}),C.addEventListener(`keydown`,e=>{e.target?.id===`code-input`&&e.key===`Enter`&&(e.preventDefault(),sn())}),addEventListener(`pointermove`,()=>{z&&Zt()}),addEventListener(`pointerdown`,()=>{w.unlock(),F?.live?.unlockAudio(),z?.player.unlockAudio(),z&&Zt()}),addEventListener(`pointerup`,()=>{w.unlock(),F?.live?.unlockAudio(),z?.player.unlockAudio()}),addEventListener(`keydown`,e=>{if(!(e.target instanceof HTMLInputElement||e.target instanceof HTMLTextAreaElement)){if(e.code===`KeyM`&&!e.repeat)Kt();else{if(!e.repeat&&F&&F.seat<0){if(e.code===`Digit1`){zt(`clap`);return}if(e.code===`Digit2`){zt(`cheer`);return}if(e.code===`Digit3`){zt(`wow`);return}}(e.code===`Enter`||e.code===`Space`)&&F?.replaying&&!F.endInfo&&!B?e.preventDefault():e.code===`Escape`&&!e.repeat&&B&&!B.exporting?(B=null,J()):(e.code===`Escape`||e.code===`Enter`)&&!e.repeat&&z&&!B?q(!0):e.code===`Escape`&&!e.repeat&&R?(R=null,U.hidden=!0):e.code===`Escape`&&!e.repeat&&F&&(F.seat<0||F.endInfo)&&(F.seat<0&&X.send({t:`watch`,matchId:null}),Y())}}}),document.addEventListener(`visibilitychange`,()=>{document.hidden?(w.hush(!0),F?.live?.release()):w.hush(!1),z?.player.suspend(document.hidden),At()}),setInterval(()=>{if(At(),!M)return;let e=performance.now()-N;if(M.nextMatch){let t=Math.max(0,Math.ceil((M.nextMatch.startsInMs-e)/1e3));for(let e of C.querySelectorAll(`[data-next-cd]`))e.textContent=String(t)}for(let t of M.bracket?.matches??[]){if(t.countdownMs<=0)continue;let n=Math.max(0,Math.ceil((t.countdownMs-e)/1e3)),r=C.querySelector(`[data-cd="${t.id}"]`);r&&(r.textContent=String(n))}if(M.phase===`voting`){let t=Math.max(0,M.votingEndsInMs-e);for(let e of C.querySelectorAll(`[data-vote-cd]`))e.textContent=Qe(t)}},250),addEventListener(`resize`,()=>{M&&!F&&!z&&M.phase!==`lobby`&&yn(M)});var Tn=performance.now(),En=0;function Dn(e){let t=Math.min(.1,Math.max(0,(e-Tn)/1e3));if(Tn=e,En+=t,F?.live){let e=F.replaying||F.seat<0||!!F.endInfo;for(let t of Ye.drainPressed())if((t===`Enter`||t===`Space`)&&F.replaying&&!F.endInfo&&!B)F.live.skipReplay?.();else if(t===`KeyL`&&e){let e=Xt()?.id;e&&Jt(e)}else if(t===`KeyR`&&e){let e=Xt()?.id;e&&Yt(e,`short`)}F.live.frame(t,En,!!F.endInfo)}else if(z&&!B)z.player.frame(S,t,En),z.player.done&&q(!0);else if(pt&&!F&&!z){let e=document.getElementById(`podium-canvas`);if(e&&e.clientWidth>0&&e.clientHeight>0){let n=Math.min(2,devicePixelRatio||1),r=Math.round(e.clientWidth*n),i=Math.round(e.clientHeight*n);(e.width!==r||e.height!==i)&&(e.width=r,e.height=i),pt.update(t);let a=e.getContext(`2d`);a.setTransform(1,0,0,1,0,0),a.clearRect(0,0,r,i),pt.draw(a,0,0,r,i,{confetti:!0,compact:!0})}}Ye.endFrame(),requestAnimationFrame(Dn)}w.music(`menu`),Z(),Gt(),requestAnimationFrame(Dn),window.__torneio={client:X,get state(){return M},get stage(){return F},get reelView(){return z},get retrying(){return rt}};