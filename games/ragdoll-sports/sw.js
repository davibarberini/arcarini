// Cache do site instalado. O vite.config.ts troca as duas linhas abaixo pela versão e pelos arquivos de cada publicação.
const VERSION = "0aca6fac7757";
const FILES = ["./","./volei/","./basquete/","./boxe/","./queimada/","./tenis/","./atleta/","./torneio/","./assets/aim-DL9fh2u1.js","./assets/athlete-CBncTB6z.js","./assets/athlete-DsiYoPIn.css","./assets/atleta-ClCmPJRg.js","./assets/basquete-BIVz3JjJ.js","./assets/bout-sxZwd6Us.js","./assets/boxe-BZZtCtNk.js","./assets/camera-I_wAwHcQ.js","./assets/client-N85MwQYp.js","./assets/crowd-M3Eac1_u.mp3","./assets/duel-BSUW0Qna.js","./assets/highlight-edit-DdUnGzRL.js","./assets/home-ByPAEeew.css","./assets/home-CPTyDhE5.js","./assets/home-Do-FKIsc.js","./assets/input-BuymjyeA.js","./assets/input-D1JYgovh.js","./assets/input-TdY06O31.js","./assets/live-BpsN7NmJ.js","./assets/live-BzvzHbxV.js","./assets/live-CTiaAxMQ.js","./assets/main-B5-m_H2j.css","./assets/main-B5si6yvi.js","./assets/main-B79_hdhB.css","./assets/main-BtywS7oT.js","./assets/main-C0fmWPSB.css","./assets/main-C4es9Wra.js","./assets/main-C8pZCO__.js","./assets/main-CzcNkehy.css","./assets/main-D86H0708.js","./assets/main-DPt57T6X.css","./assets/main-DxDox9GT.js","./assets/main-LK57yYVE.css","./assets/match-CgFE9ViO.js","./assets/motion-Buvi7q3K.js","./assets/preload-helper-DclECHGd.js","./assets/preview-BEocDVkb.js","./assets/preview-BTO8NPvN.js","./assets/preview-CBOTpU12.js","./assets/preview-RmCMIB-3.js","./assets/preview-clips-9hIdrlXr.json","./assets/preview-clips-BDzZBfxH.json","./assets/preview-clips-DmblgO4C.json","./assets/preview-clips-DmtS40KZ.json","./assets/preview-clips-bwADzrxf.json","./assets/preview-fMlW4RBP.js","./assets/preview-rT0tooTp.js","./assets/protocol-Bl1NlCIz.js","./assets/protocol-DksBjDvS.js","./assets/protocol-DyiT8UAD.js","./assets/pwa-CxeWIXH_.js","./assets/queimada-BtV03RHx.js","./assets/replays-D31SjgF1.js","./assets/replays-Dbov8wwh.js","./assets/replays-eiWU-07X.js","./assets/replays-vlNTOHMh.js","./assets/replays-zCsjO_5_.js","./assets/rolldown-runtime-XKyaHtl9.js","./assets/sideways-CA36YseG.css","./assets/sideways-CZ7LW9fm.js","./assets/src-nhV8juqd.js","./assets/src-wKaFzVYl.js","./assets/store-CFXlTkIi.js","./assets/synth-KEx9bjxu.js","./assets/tenis-BuW_Addh.js","./assets/torneio-CrJjt70h.js","./assets/volei-rKSNN1Bi.js"];

// Atualização não espera ninguém: a versão nova entra assim que chega.
self.addEventListener('install', (e) => e.waitUntil(caches.open(VERSION).then((c) => c.addAll(FILES)).then(() => self.skipWaiting())));
self.addEventListener('activate', (e) => e.waitUntil(caches.keys().then((keys) => Promise.all(keys.filter((k) => k !== VERSION).map((k) => caches.delete(k)))).then(() => self.clients.claim())));

self.addEventListener('fetch', (e) => {
  const {request} = e, url = new URL(request.url);
  if (request.method !== 'GET' || url.origin !== location.origin) return;
  // Os arquivos de assets/ têm o conteúdo no nome: o guardado é sempre o certo.
  if (url.pathname.includes('/assets/')) e.respondWith(caches.match(request).then((hit) => hit ?? fetch(request).then((res) => keep(request, res))));
  // Página: sempre a da internet; a guardada só entra sem conexão.
  else if (request.mode === 'navigate') e.respondWith(fetch(request).catch(() => caches.match(request, {ignoreSearch: true}).then((hit) => hit ?? Response.error())));
});

async function keep(request, res) {
  if (res.ok) await (await caches.open(VERSION)).put(request, res.clone());
  return res;
}
