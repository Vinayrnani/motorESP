#ifndef WEB_UI_H
#define WEB_UI_H

#include <Arduino.h>

const char _TAB_BAR[] PROGMEM = R"rawliteral(
<nav class="tab-bar">
  <a href="/" TAB_CTRL><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 11-11.31 0z"/></svg>Control</a>
  <a href="/dashboard" TAB_DASH><svg viewBox="0 0 24 24"><line x1="18" y1="20" x2="18" y2="10"/><line x1="12" y1="20" x2="12" y2="4"/><line x1="6" y1="20" x2="6" y2="14"/></svg>Dashboard</a>
  <a href="/settings" TAB_SET><svg viewBox="0 0 24 24"><line x1="4" y1="21" x2="4" y2="3"/><line x1="12" y1="21" x2="12" y2="3"/><line x1="20" y1="21" x2="20" y2="3"/><line x1="1" y1="14" x2="7" y2="14"/><line x1="17" y1="16" x2="23" y2="16"/></svg>Settings</a>
  <a href="/data" TAB_DATA><svg viewBox="0 0 24 24"><path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/><polyline points="14,2 14,8 20,8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>Data</a>
</nav>)rawliteral";

// ============================================
// CONTROL PAGE (/)
// ============================================
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>motorESP</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Ctext y='.9em' font-size='90'%3E💧%3C/text%3E%3C/svg%3E">
<style>
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
:root{--ink:#10202c;--muted:#52677a;--line:#d4e0e6;--paper:#eef3f5;--accent:#0f766e;--accent-2:#0e7490;--ok:#15803d;--warn:#b45309;--danger:#b91c1c}
html{background:var(--paper)}
body{font-family:ui-sans-serif,system-ui,'Segoe UI Variable','Segoe UI',sans-serif;background:radial-gradient(900px 420px at 8% -8%,rgba(15,118,110,.16),transparent 62%),radial-gradient(700px 380px at 105% 8%,rgba(14,116,144,.14),transparent 60%),linear-gradient(180deg,#f7fafb 0%,var(--paper) 55%,#e7eef1 100%);background-attachment:fixed;color:var(--ink);min-height:100dvh;overflow-x:hidden}
body::before{content:'';position:fixed;inset:0;z-index:0;pointer-events:none;opacity:.3;background-image:linear-gradient(rgba(16,32,44,.04) 1px,transparent 1px),linear-gradient(90deg,rgba(16,32,44,.04) 1px,transparent 1px);background-size:24px 24px}
.app{position:relative;z-index:1;max-width:480px;margin:0 auto;padding:16px 16px calc(190px + env(safe-area-inset-bottom,0))}
h1,.hero-status{font-family:'Iowan Old Style','Palatino Linotype',Palatino,Georgia,serif}

.hdr{display:flex;align-items:center;justify-content:space-between;padding:6px 0 10px;margin-bottom:10px;animation:arrive .45s both}
.hdr-left{display:flex;align-items:center;gap:11px;min-width:0}
.hdr-logo{width:42px;height:42px;flex-shrink:0;background:linear-gradient(135deg,#0f766e,#0e7490);border-radius:13px;display:flex;align-items:center;justify-content:center;font-size:20px;box-shadow:0 8px 18px -8px rgba(15,118,110,.65),inset 0 1px 0 rgba(255,255,255,.35)}
.hdr h1{font-size:20px;font-weight:700;color:var(--ink);letter-spacing:-.02em;line-height:1.1}
.hdr-sub{font-size:11px;color:var(--muted);margin-top:2px;font-variant-numeric:tabular-nums}
.hdr-right{display:flex;align-items:center;gap:8px}
.sch-toggle{position:relative;display:inline-block;width:44px;height:24px;cursor:pointer;flex-shrink:0}
.sch-toggle input{opacity:0;width:0;height:0;position:absolute}
.sch-track{position:absolute;inset:0;background:#c2d0d8;border-radius:12px;transition:background .25s}
.sch-toggle input:checked+.sch-track{background:var(--accent)}
.sch-knob{position:absolute;top:3px;left:3px;width:18px;height:18px;background:#fff;border-radius:50%;box-shadow:0 1px 4px rgba(16,32,44,.28);transition:transform .25s;pointer-events:none}
.sch-toggle input:checked~.sch-knob{transform:translateX(20px)}
.sch-lbl{font-size:11px;font-weight:800;letter-spacing:.06em;min-width:24px}
.sch-lbl.on{color:var(--accent)}.sch-lbl.off{color:#718396}

.test-badge{display:none;align-items:center;gap:6px;background:#fff7ed;color:#9a3412;padding:8px 14px;border-radius:12px;font-size:11px;font-weight:800;letter-spacing:.08em;margin-bottom:10px;border:1px solid #fed7aa;box-shadow:0 2px 8px rgba(180,83,9,.08)}
.test-badge.on{display:flex}

.sch-bar{position:relative;z-index:2;display:flex;align-items:center;justify-content:space-between;gap:10px;background:rgba(255,255,255,.88);border:1px solid var(--line);border-radius:14px;padding:9px 12px;margin:0 0 10px;box-shadow:0 2px 8px rgba(16,32,44,.05);animation:arrive .5s .08s both}
.sch-left{display:flex;align-items:center;gap:8px;min-width:0}
.sch-cap{font-size:12px;font-weight:800;letter-spacing:.04em;color:var(--ink)}
.sch-count{font-size:11px;font-weight:800;font-variant-numeric:tabular-nums;padding:2px 8px;border-radius:10px;background:#eef3f5;color:#64748b}
.sch-count.on{background:#dbeafe;color:#1e40af}
.sch-right{display:flex;align-items:center;gap:8px}
.gear-btn{display:inline-flex;align-items:center;justify-content:center;width:30px;height:30px;border-radius:9px;border:1px solid var(--line);background:#f8fafb;color:#475569;cursor:pointer;transition:background .15s,color .15s}
.gear-btn:hover{background:#eaf2f3;color:var(--accent)}
.gear-btn svg{width:16px;height:16px;stroke:currentColor;fill:none;stroke-width:2}

.prot-bar{position:relative;z-index:2;display:flex;align-items:center;justify-content:space-between;gap:8px;padding:8px 12px;border-radius:12px;font-size:12px;font-weight:700;margin-bottom:12px;border:1px solid var(--line);background:#f8fafc;color:#475569}
.prot-bar.prot-ok{background:#f0fdf4;border-color:#bbf7d0;color:#166534}
.prot-bar.prot-inact{background:#fff7ed;border-color:#fed7aa;color:#9a3412}
.prot-left{display:flex;align-items:center;gap:6px}
.prot-dot{width:8px;height:8px;border-radius:50%;background:#94a3b8;flex-shrink:0}
.prot-ok .prot-dot{background:#16a34a}
.prot-inact .prot-dot{background:#ea580c}
.prot-reason{font-size:11px;font-weight:600;display:flex;align-items:center;gap:2px}

.hero{position:relative;z-index:1;background:linear-gradient(160deg,rgba(255,255,255,.98),rgba(247,250,251,.94));border:1px solid var(--line);border-radius:24px;padding:18px 12px 16px;margin-bottom:14px;text-align:center;box-shadow:0 18px 40px -24px rgba(16,32,44,.45),0 2px 8px rgba(16,32,44,.04),inset 0 1px 0 #fff;animation:arrive .5s .06s both;overflow:visible}
.hero::before{content:'';position:absolute;inset:0;z-index:0;pointer-events:none;border-radius:24px;background:radial-gradient(circle at 50% 28%,rgba(15,118,110,.09),transparent 58%)}
.hero-ring{position:relative;z-index:1;width:min(300px,calc(100vw - 84px));height:min(300px,calc(100vw - 84px));aspect-ratio:1;margin:0 auto 10px}
.ring-circle{position:absolute;inset:11.7%;border-radius:50%;border:3px solid #c7d5dc;display:flex;align-items:center;justify-content:center;flex-direction:column;gap:2px;transition:border-color .3s,box-shadow .3s,background .3s;z-index:1;background:radial-gradient(circle at 50% 22%,#fff,#f7fafb 72%);padding:10% 10% 7%;box-shadow:inset 0 2px 10px rgba(16,32,44,.05)}
.ring-ok .ring-circle{border-color:var(--ok);box-shadow:0 0 24px rgba(21,128,61,.14),inset 0 2px 10px rgba(16,32,44,.04)}
.ring-stop .ring-circle{border-color:#c7d5dc}
.ring-warn .ring-circle{border-color:#d97706;box-shadow:0 0 24px rgba(217,119,6,.14),inset 0 2px 10px rgba(16,32,44,.04)}
.ring-alarm .ring-circle{border-color:var(--danger);box-shadow:0 0 24px rgba(185,28,28,.16),inset 0 2px 10px rgba(16,32,44,.04);animation:pulse-ring 1.8s ease-in-out infinite}
.ring-ok .status-icon{color:var(--ok)}
.ring-stop .status-icon{color:#718396}
.ring-warn .status-icon{color:#b45309}
.ring-alarm .status-icon{color:var(--danger)}
@keyframes pulse-ring{0%,100%{box-shadow:0 0 20px rgba(185,28,28,.12),inset 0 2px 10px rgba(16,32,44,.04)}50%{box-shadow:0 0 34px rgba(185,28,28,.26),inset 0 2px 10px rgba(16,32,44,.04)}}
.status-icon{font-size:clamp(20px,5.4vw,26px);line-height:1}
.hero-status{font-size:clamp(12px,3.4vw,16px);font-weight:700;letter-spacing:-.01em;line-height:1.12;max-width:100%;white-space:normal;overflow-wrap:anywhere;margin-top:3px}
.hero-status.ok{color:var(--ok)}.hero-status.stop{color:#64788a}.hero-status.warn{color:#b45309}.hero-status.alarm{color:var(--danger)}
.hero-desc{font-size:clamp(10px,2.8vw,11px);color:var(--muted);line-height:1.35;max-width:88%;margin:3px auto 0}
.jewel{position:absolute;z-index:2;width:clamp(39px,16.5%,50px);aspect-ratio:1;border-radius:50%;display:flex;flex-direction:column;align-items:center;justify-content:center;border:2px solid;transition:all .3s;background:#fff;cursor:default;transform:translate(-50%,-50%);box-shadow:0 4px 10px -4px rgba(16,32,44,.3)}
.jewel-val{font-size:clamp(11px,3.5vw,14px);font-weight:800;line-height:1;font-variant-numeric:tabular-nums}
.jewel-lbl{font-size:clamp(7px,2.3vw,9px);font-weight:700;text-transform:uppercase;letter-spacing:.06em;opacity:.85;line-height:1;margin-top:2px}
.jewel.j-normal{border-color:#16a34a;background:#ecfdf5;color:#166534}
.jewel.j-warn{border-color:#d97706;background:#fffbeb;color:#92400e}
.jewel.j-crit{border-color:#dc2626;background:#fef2f2;color:#991b1b}
.jewel.j-off{border-color:#cbd5e1;background:#f1f5f9;color:#475569}
.jewel.j-na{border-color:#cbd5e1;background:#f1f5f9;color:#64748b}
.jewel.volt{left:16.8%;top:30.8%}
.jewel.curr{left:83.2%;top:30.8%}
.jewel.pwr{left:16.8%;top:69.2%}
.jewel.pf{left:83.2%;top:69.2%}
.jewel.timer{left:50%;top:88.3%;cursor:default}
.jewel.timer .timer-info{font-size:8px;opacity:.6;cursor:pointer;margin-left:1px}
.hero-tags{position:relative;z-index:1;display:flex;flex-wrap:wrap;gap:6px;justify-content:center;margin-top:4px;min-height:18px}
.hero-tag{display:inline-flex;align-items:center;gap:4px;padding:4px 10px;border-radius:20px;font-size:10px;font-weight:700;letter-spacing:.03px;border:1px solid rgba(16,32,44,.06)}
.ht-sch{background:#dbeafe;color:#1e40af}.ht-retry{background:#ede9fe;color:#5b21b6}.ht-maxrun{background:#fef3c7;color:#92400e}
.ht-meter{background:#1e293b;color:#f1f5f9}
.readings{display:none}

.reason-card{position:relative;z-index:1;display:none;background:#fff;border:1px solid var(--line);border-left:3px solid var(--warn);border-radius:16px;padding:14px 16px;margin-bottom:14px;box-shadow:0 12px 28px -22px rgba(16,32,44,.55)}
.reason-card.on{display:block;animation:arrive .35s both}
.reason-banner{border-radius:10px;padding:10px 14px;font-size:12px;font-weight:700;margin-bottom:10px;line-height:1.5}
.rb-warn{background:#fff7ed;color:#9a3412;border:1px solid #fed7aa}
.rb-danger{background:#fef2f2;color:#991b1b;border:1px solid #fecaca}
.rb-info{background:#eff6ff;color:#1e40af;border:1px solid #bfdbfe}
.rr{display:flex;justify-content:space-between;padding:6px 0;font-size:12px;border-bottom:1px solid #eef3f5}
.rr:last-child{border-bottom:none}
.rr span{color:var(--muted)}.rr b{color:var(--ink);font-variant-numeric:tabular-nums}
.reason-detail{font-size:12px;color:var(--muted);line-height:1.5;padding:2px 0}
.reason-action{font-size:12px;color:var(--ink);font-weight:700;line-height:1.5;padding:4px 0 0}
.info-tip{position:relative;display:inline-block;margin-left:4px;cursor:help;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;touch-action:manipulation}
.info-tip .tip{display:none;position:absolute;bottom:calc(100% + 6px);left:50%;transform:translateX(-50%);background:#1e293b;color:#f1f5f9;font-size:10px;line-height:1.5;font-weight:400;padding:8px 10px;border-radius:8px;white-space:normal;text-align:left;width:max-content;max-width:min(260px,78vw);z-index:20}
.info-tip:hover .tip{display:block}
.info-tip.tap .tip{display:block}
.info-tip .tip::after{content:'';position:absolute;top:100%;left:50%;transform:translateX(-50%);border:5px solid transparent;border-top-color:#1e293b}
@media(max-width:600px){.info-tip .tip{position:fixed;left:50%;transform:translateX(-50%);bottom:auto;top:14vh;max-width:86vw}.info-tip .tip::after{display:none}}
.hero-status .info-tip{font-size:10px;vertical-align:super;margin-left:4px}
.hero-status .info-tip .tip{white-space:normal;max-width:250px;text-align:left}
.hero-tag.ht-meter{background:#1e293b;color:#f1f5f9}

.mode-row{position:relative;z-index:1;display:flex;align-items:center;gap:10px;margin:0 0 14px;animation:arrive .5s .12s both}
.mode-cap{font-size:10px;font-weight:800;letter-spacing:.14em;text-transform:uppercase;color:var(--muted);white-space:nowrap}
.mode-seg{display:grid;grid-template-columns:repeat(3,1fr);gap:3px;flex:1;min-width:0;background:rgba(255,255,255,.78);border:1px solid var(--line);border-radius:12px;padding:3px;box-shadow:0 2px 8px rgba(16,32,44,.05)}
.mode-btn{min-width:0;border:0;border-radius:9px;background:transparent;color:var(--muted);font-size:11px;font-weight:700;letter-spacing:.01em;padding:8px 3px;cursor:pointer;transition:background .18s,color .18s,box-shadow .18s,transform .18s}
.mode-btn:hover{background:#eaf2f3}
.mode-btn:active{transform:scale(.97)}
.mode-btn.active{background:linear-gradient(135deg,var(--accent),var(--accent-2));color:#fff;box-shadow:0 3px 10px rgba(15,118,110,.28)}
.sch-modal{position:fixed;inset:0;z-index:130;display:none;align-items:flex-end;justify-content:center;background:rgba(16,32,44,.45);-webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px)}
.sch-modal.on{display:flex}
.sch-sheet{width:100%;max-width:480px;max-height:85vh;overflow-y:auto;background:#fff;border-radius:20px 20px 0 0;padding:16px 16px 22px;box-shadow:0 -12px 40px rgba(16,32,44,.25);animation:arrive .25s both}
.sch-sheet-hdr{display:flex;align-items:center;justify-content:space-between;margin-bottom:10px}
.sch-sheet-hdr h2{margin:0;font-size:16px;font-weight:800;color:var(--ink)}
.sch-close{border:0;background:#eef3f5;color:#475569;width:30px;height:30px;border-radius:50%;font-size:18px;line-height:1;cursor:pointer}
.sch-slot{border:1px solid var(--line);border-radius:12px;padding:10px 12px;margin-bottom:10px;background:#fafcfd}
.sch-slot-top{display:flex;align-items:center;justify-content:space-between;margin-bottom:8px;font-size:13px;font-weight:700}
.sch-times{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-bottom:8px}
.sch-times label{display:block;font-size:10px;font-weight:700;color:var(--muted);margin-bottom:2px}
.sch-times input{width:100%;padding:6px 8px;border:1px solid var(--line);border-radius:8px;font-size:13px;box-sizing:border-box}
.sch-days{display:flex;gap:4px}
.sch-day{flex:1;text-align:center;padding:5px 0;border-radius:7px;font-size:11px;font-weight:700;background:#eef3f5;color:#64748b;cursor:pointer;user-select:none}
.sch-day.active{background:var(--accent);color:#fff}
.sch-save{width:100%;margin-top:4px}
.mode-btn:focus-visible,.act:focus-visible,.sch-toggle:focus-within,.gear-btn:focus-visible{outline:2px solid var(--accent-2);outline-offset:2px}

.sticky-ctrl{position:fixed;bottom:calc(52px + env(safe-area-inset-bottom,0));left:0;right:0;z-index:9;padding:10px 16px calc(10px + env(safe-area-inset-bottom,0));background:rgba(255,255,255,.94);-webkit-backdrop-filter:blur(12px);backdrop-filter:blur(12px);border-top:1px solid var(--line);box-shadow:0 -10px 30px -18px rgba(16,32,44,.55);pointer-events:none;animation:fadeUp .5s .15s both}
.sticky-ctrl>*{pointer-events:auto}
.sticky-inner{max-width:480px;margin:0 auto}
.actions{display:flex;flex-direction:column;gap:8px;margin-bottom:2px}
.act{min-height:44px;padding:9px 14px;border:none;border-radius:13px;font-size:14px;font-weight:800;letter-spacing:.04em;line-height:1.1;cursor:pointer;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:2px;transition:transform .12s,box-shadow .2s,filter .2s,opacity .2s}
.act:active{transform:scale(.97)}
.act:disabled{opacity:.42;cursor:not-allowed;transform:none;filter:grayscale(.35)}
.act-sub{font-size:10px;font-weight:700;letter-spacing:.05em;opacity:.82;margin-top:1px;font-variant-numeric:tabular-nums}
.act:not(:disabled) .act-sub{display:none}
.act-row{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.go{background:linear-gradient(135deg,#14805f,#0f766e);color:#fff;box-shadow:0 6px 16px -6px rgba(15,118,110,.9);font-size:15px}
.stop-btn{background:linear-gradient(135deg,#dc2626,#b91c1c);color:#fff;box-shadow:0 6px 16px -6px rgba(185,28,28,.85);font-size:15px}
.reset-btn{background:#e7eef1;color:#52677a;font-size:12px;border-radius:11px;font-weight:700}
.reset-btn:not(:disabled){background:linear-gradient(135deg,#475569,#334155);color:#fff;box-shadow:0 4px 12px -5px rgba(51,65,85,.8)}
.reset-btn[hidden]{display:none}

.floating-msg{position:fixed;top:calc(10px + env(safe-area-inset-top,0));left:50%;transform:translateX(-50%);z-index:100;background:#10202c;color:#fff;padding:9px 16px;border-radius:10px;font-size:12px;font-weight:700;box-shadow:0 10px 24px -10px rgba(16,32,44,.8);max-width:calc(100vw - 24px);text-align:center;display:none;pointer-events:none;animation:drop .25s both}
.floating-msg.good{background:var(--ok)}.floating-msg.bad{background:var(--danger)}.floating-msg.info{background:var(--accent-2)}

.tab-bar{position:fixed;bottom:0;left:0;right:0;background:rgba(255,255,255,.96);-webkit-backdrop-filter:blur(12px);backdrop-filter:blur(12px);display:flex;border-top:1px solid var(--line);z-index:10;box-shadow:0 -2px 10px rgba(16,32,44,.05);padding-bottom:env(safe-area-inset-bottom,0)}
.tab-bar a{flex:1;display:flex;flex-direction:column;align-items:center;padding:10px 0 8px;text-decoration:none;color:#8295a4;font-size:10px;font-weight:700;gap:3px;position:relative;transition:color .15s}
.tab-bar a.active{color:var(--accent)}
.tab-bar a.active::before{content:'';position:absolute;top:0;left:25%;right:25%;height:2px;background:var(--accent);border-radius:0 0 2px 2px}
.tab-bar a:active{opacity:.7}
.tab-bar svg{width:20px;height:20px;stroke-width:2;stroke:currentColor;fill:none;flex-shrink:0}

.offline-toast{position:fixed;top:56px;left:50%;transform:translateX(-50%);background:#9a3412;color:#fff;padding:6px 14px;border-radius:10px;font-size:11px;font-weight:700;z-index:99;display:none;max-width:calc(100vw - 24px);box-shadow:0 8px 20px -8px rgba(154,52,18,.85)}

.ct-ask{position:fixed;inset:0;z-index:120;display:none;align-items:center;justify-content:center;padding:20px;background:rgba(16,32,44,.45);-webkit-backdrop-filter:blur(3px);backdrop-filter:blur(3px)}
.ct-ask.on{display:flex}
.ct-card{width:100%;max-width:330px;background:#fff;border:1px solid var(--line);border-radius:18px;padding:16px 16px 14px;box-shadow:0 24px 60px -24px rgba(16,32,44,.65),0 2px 8px rgba(16,32,44,.12),inset 0 1px 0 #fff;animation:arrive .3s both}
.ct-ask-text{font-size:13px;line-height:1.5}
.ct-obs{display:block;color:var(--muted)}
.ct-q{display:block;margin-top:5px;font-family:'Iowan Old Style','Palatino Linotype',Palatino,Georgia,serif;font-size:17px;font-weight:700;color:var(--ink);letter-spacing:-.01em;line-height:1.3}
.ct-hint{display:block;margin-top:7px;font-size:11px;color:var(--muted);line-height:1.45}
.ct-btns{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:14px}
.ct-btns .act{font-size:13px;letter-spacing:.02em}
body.ct-open{overflow:hidden}
@keyframes arrive{from{opacity:0;transform:translateY(10px)}to{opacity:1;transform:none}}
@keyframes fadeUp{from{opacity:0}to{opacity:1}}
@keyframes drop{from{opacity:0;transform:translate(-50%,-8px)}to{opacity:1;transform:translate(-50%,0)}}
@media(prefers-reduced-motion:reduce){.hdr,.hero,.reason-card.on,.mode-row,.sticky-ctrl,.floating-msg,.ct-card{animation:none}.ring-alarm .ring-circle{animation:none}.act,.mode-btn{transition:none}}
</style>
</head>
<body>
<div class="floating-msg" id="msg"></div>

<div class="ct-ask" id="ctAsk" role="dialog" aria-modal="true" aria-labelledby="ctAskText" aria-hidden="true">
  <div class="ct-card">
    <p class="ct-ask-text" id="ctAskText"><span class="ct-obs">The power meter shows voltage but no amps.</span><span class="ct-q">Is the current clamp connected?</span><span class="ct-hint">(The black round coil around the incoming line wire.)</span></p>
    <div class="ct-btns">
      <button type="button" class="act go" id="ctConnected">Connected</button>
      <button type="button" class="act reset-btn" id="ctMissing">Not Connected</button>
    </div>
  </div>
</div>
<div class="sch-modal" id="schModal" role="dialog" aria-modal="true" aria-hidden="true">
  <div class="sch-sheet">
    <div class="sch-sheet-hdr"><h2>Schedules</h2><button type="button" class="sch-close" id="schClose" aria-label="Close">&times;</button></div>
    <div id="schModalHint" style="font-size:11px;color:var(--muted);margin-bottom:10px"></div>
    <div id="schSlots"></div>
    <button type="button" class="act go sch-save" id="schSaveBtn">SAVE SCHEDULES</button>
  </div>
</div>

<div class="app">
  <div class="hdr">
    <div class="hdr-left">
      <div class="hdr-logo">💧</div>
      <div><h1>Pump Control</h1><div class="hdr-sub" id="subLine">connecting…</div></div>
    </div>
  </div>

  <div class="test-badge" id="testBanner">Test readings are ON</div>

  <div class="sch-bar">
    <div class="sch-left">
      <span class="sch-cap">Schedule</span>
      <span class="sch-count" id="schCount">0/3</span>
    </div>
    <div class="sch-right">
      <label class="sch-toggle" title="Enable or disable automatic schedules"><input type="checkbox" id="schChk"><span class="sch-track"></span><span class="sch-knob"></span></label>
      <span class="sch-lbl off" id="schLbl">OFF</span>
      <button type="button" class="gear-btn" id="schGearBtn" title="Edit schedules" aria-label="Edit schedules"><svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 00.33 1.82l.06.06a2 2 0 01-2.83 2.83l-.06-.06a1.65 1.65 0 00-1.82-.33 1.65 1.65 0 00-1 1.51V21a2 2 0 01-4 0v-.09A1.65 1.65 0 009 19.4a1.65 1.65 0 00-1.82.33l-.06.06a2 2 0 01-2.83-2.83l.06-.06a1.65 1.65 0 00.33-1.82 1.65 1.65 0 00-1.51-1H3a2 2 0 010-4h.09A1.65 1.65 0 004.6 9a1.65 1.65 0 00-.33-1.82l-.06-.06a2 2 0 012.83-2.83l.06.06a1.65 1.65 0 001.82.33H9a1.65 1.65 0 001-1.51V3a2 2 0 014 0v.09a1.65 1.65 0 001 1.51 1.65 1.65 0 001.82-.33l.06-.06a2 2 0 012.83 2.83l-.06.06a1.65 1.65 0 00-.33 1.82V9a1.65 1.65 0 001.51 1H21a2 2 0 010 4h-.09a1.65 1.65 0 00-1.51 1z"/></svg></button>
    </div>
  </div>

  <div class="prot-bar" id="protBar">
    <div class="prot-left"><span class="prot-dot"></span><span>Protection: <b id="protState">--</b></span></div>
    <div class="prot-reason" id="protReason"></div>
  </div>

  <div class="hero ring-stop" id="heroWrap">
    <div class="hero-ring">
      <div class="jewel volt j-off" id="gVolt" title="Mains voltage"><span class="jewel-val" id="gvVolt">--</span><span class="jewel-lbl">Volts</span></div>
      <div class="jewel curr j-off" id="gCurr"><span class="jewel-val" id="gvCurr">--</span><span class="jewel-lbl">Amps</span></div>
      <div class="ring-circle"><span class="status-icon" id="statusIcon">&#9889;</span><div class="hero-status stop" id="statusBig">Off</div><div class="hero-desc" id="statusPlain">Getting the latest readings…</div></div>
      <div class="jewel pwr j-off" id="gPwr" title="Power being used"><span class="jewel-val" id="gvPwr">--</span><span class="jewel-lbl">Watts</span></div>
      <div class="jewel pf j-off" id="gPf" title="Power factor"><span class="jewel-val" id="gvPf">--</span><span class="jewel-lbl">PF</span></div>
      <div class="jewel timer j-off" id="gTimer" title="Run time"><span class="jewel-val" id="gvTimer">--</span><span class="jewel-lbl">Run<span class="timer-info" id="timerInfo" title="Longest allowed run time">&#9432;</span></span></div>
    </div>
    <div class="hero-tags" id="heroTags"></div>
  </div>

  <div class="reason-card" id="reasonPanel">
    <div class="reason-banner rb-warn" id="reasonBanner"></div>
    <div class="reason-detail" id="reasonDetail"></div>
    <div class="reason-action" id="reasonAction"></div>
  </div>
</div>

<div class="sticky-ctrl">
  <div class="sticky-inner">
    <div class="actions">
      <div class="act-row">
        <button class="act go" id="btnStart" type="button" aria-label="Start pump">START<span class="act-sub"></span></button>
        <button class="act stop-btn" id="btnStop" type="button" aria-label="Stop pump">STOP<span class="act-sub"></span></button>
      </div>
      <button class="act reset-btn" id="btnReset" type="button" hidden disabled aria-label="Reset safety stop">RESET<span class="act-sub"></span></button>
    </div>
  </div>
</div>

<nav class="tab-bar">
  <a href="/" class="active"><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 11-11.31 0z"/></svg>Control</a>
  <a href="/dashboard"><svg viewBox="0 0 24 24"><line x1="18" y1="20" x2="18" y2="10"/><line x1="12" y1="20" x2="12" y2="4"/><line x1="6" y1="20" x2="6" y2="14"/></svg>Dashboard</a>
  <a href="/settings"><svg viewBox="0 0 24 24"><line x1="4" y1="21" x2="4" y2="3"/><line x1="12" y1="21" x2="12" y2="3"/><line x1="20" y1="21" x2="20" y2="3"/><line x1="1" y1="14" x2="7" y2="14"/><line x1="17" y1="16" x2="23" y2="16"/></svg>Settings</a>
  <a href="/data"><svg viewBox="0 0 24 24"><path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/><polyline points="14,2 14,8 20,8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>Data</a>
</nav>

<div class="offline-toast" id="offlineToast">⚠ offline — retrying…</div>

<script>
const $=id=>document.getElementById(id);
let openTipIdx=-1;
function applyTip(){var tips=document.querySelectorAll('.info-tip');for(var i=0;i<tips.length;i++)tips[i].classList.toggle('tap',i===openTipIdx)}
const TRIP_PLAIN={Overcurrent:'Pump overload — drew too much power',DryRun:'No water — the pump ran dry',
  OverVoltage:'Voltage too high — the power supply is unsafe',UnderVoltage:'Voltage too low — the power supply is unsafe',
  PZEMFault:'Meter not responding — readings are unavailable',StartFail:'Start problem — the motor did not start'};
const RESET_CHECKS={Overcurrent:'Too much power. Check nothing is blocking the pump.',
  DryRun:'No water. Check the inlet is under water and clear.',
  OverVoltage:'Voltage too high. Check the power supply is back to normal.',
  UnderVoltage:'Voltage too low. Check the power supply is back to normal.',
  PZEMFault:'Meter not responding. Check its wires are connected.',
  StartFail:'Would not start. Check the switch, fuse and wires.'};
function isCurrentTrip(n){return n==='Overcurrent'||n==='DryRun'||n==='StartFail'}
const CODE_LBL=['Off','Starting from the app','Starting on schedule','Starting from the wall switch','Restarting after a stop (app)','Restarting after a stop (schedule)','Restarting after a stop (wall switch)','Running from the app','Running on schedule','Running from the wall switch','Restarted after a stop (app)','Restarted after a stop (schedule)','Restarted after a stop (wall switch)','Running on app and schedule','Running on wall switch and schedule','Restarted after a stop (app and schedule)','Restarted after a stop (wall switch and schedule)','Stopping from the app','Stopping on schedule','Stopping — run time finished','Stopped — overload','Stopped — no water','Stopped — voltage too high','Stopped — voltage too low','Stopped — meter not responding','Stopped — motor did not start','Control is off'];
const CAUSES_STARTFAIL='Possible causes: a faulty switch, a blown fuse, a stuck motor, or a broken wire';
const CODE_TIP=['','Starting — the app asked the pump to start.','Starting — the set start time was reached.','Starting — the wall switch started the pump.','Starting again after a safety stop that came from the app.','Starting again after a safety stop that came from the schedule.','Starting again after a safety stop that came from the wall switch.','Running — started from the app.','Running — the schedule is on.','Running — started by the wall switch.','Running again after a safety stop that came from the app.','Running again after a safety stop that came from the schedule.','Running again after a safety stop that came from the wall switch.','Running because the schedule and the app both asked for it.','Running because the schedule and the wall switch both asked for it.','Running again after a safety stop, from the app and schedule.','Running again after a safety stop, from the wall switch and schedule.','Stopping — the app asked the pump to stop.','Stopping — the set stop time was reached.','Stopping — the pump has run long enough.','Stopped — the pump drew too much power.','Stopped — no water was detected.','Stopped — the voltage was too high.','Stopped — the voltage was too low.','Stopped — the meter stopped responding.',CAUSES_STARTFAIL,'Pump control is off. Readings are still shown.'];
let _offlineEl=null, _offlineT=null;
function setupOffline(){
  _offlineEl=$('offlineToast');
  const of=window.fetch;
  window.fetch=function(){
    const p=of.apply(this,arguments);
    p.then(()=>{if(_offlineEl)_offlineEl.style.display='none';if(_offlineT){clearTimeout(_offlineT);_offlineT=null}})
     .catch(()=>{if(_offlineEl){_offlineEl.style.display='block';if(_offlineT)clearTimeout(_offlineT);_offlineT=setTimeout(()=>{if(_offlineEl)_offlineEl.style.display='none'},8000)}});
    return p;
  };
}
setupOffline();

$('schChk').addEventListener('change',()=>{
  const on=$('schChk').checked;
  setSchUI(on,S.schEnabledCount||0,S.schTotal||3);
  fetch('/control?action=schedule&state='+(on?1:0)).then(r=>r.text()).then(m=>{feed('✓ '+plainMsg(m),'good');setTimeout(refresh,250)}).catch(()=>{feed('Could not update schedule.','bad');refresh()});
});
function setSchUI(on,cnt,tot){
  $('schChk').checked=!!on;
  $('schLbl').textContent=on?'ON':'OFF';
  $('schLbl').className='sch-lbl '+(on?'on':'off');
  const c=$('schCount');
  c.textContent=(cnt||0)+'/'+(tot||3);
  c.classList.toggle('on',!!on&&(cnt||0)>0);
}
const DAYS=['S','M','T','W','T','F','S'];
function openSchModal(){
  const m=$('schModal');m.classList.add('on');m.setAttribute('aria-hidden','false');
  $('schModalHint').textContent='Loading schedules…';
  fetch('/settings/api').then(r=>r.json()).then(s=>{
    $('schModalHint').textContent=s.timeValid?'✓ Controller clock is synced':'⏳ Controller clock not synced yet — schedules will run once synced';
    let html='';
    for(let i=0;i<3;i++){
      const en=!!s['sch'+i+'Enabled'];
      const st=String(s['sch'+i+'StartH']||0).padStart(2,'0')+':'+String(s['sch'+i+'StartM']||0).padStart(2,'0');
      const sp=String(s['sch'+i+'StopH']||0).padStart(2,'0')+':'+String(s['sch'+i+'StopM']||0).padStart(2,'0');
      const days=s['sch'+i+'Days']||0x7F;
      html+='<div class="sch-slot"><div class="sch-slot-top"><span>Schedule '+(i+1)+'</span><label><input type="checkbox" id="mSchEn'+i+'"'+(en?' checked':'')+'> Enable</label></div>'
        +'<div class="sch-times"><div><label>Start</label><input type="time" id="mSchSt'+i+'" value="'+st+'"></div>'
        +'<div><label>Stop</label><input type="time" id="mSchSp'+i+'" value="'+sp+'"></div></div>'
        +'<div class="sch-days" data-i="'+i+'">'+DAYS.map((d,di)=>'<div class="sch-day'+((days&(1<<di))?' active':'')+'" data-bit="'+(1<<di)+'">'+d+'</div>').join('')+'</div></div>';
    }
    $('schSlots').innerHTML=html;
    $('schSlots').querySelectorAll('.sch-day').forEach(el=>el.addEventListener('click',()=>el.classList.toggle('active')));
  }).catch(()=>{$('schModalHint').textContent='Could not load schedules.'});
}
function closeSchModal(){const m=$('schModal');m.classList.remove('on');m.setAttribute('aria-hidden','true')}
$('schGearBtn').onclick=openSchModal;
$('schClose').onclick=closeSchModal;
$('schModal').addEventListener('click',e=>{if(e.target===$('schModal'))closeSchModal()});
$('schSaveBtn').onclick=async()=>{
  const p=new URLSearchParams();
  for(let i=0;i<3;i++){
    const en=$('mSchEn'+i);if(!en)continue;
    p.append('sch'+i+'Enabled',en.checked?'1':'0');
    const st=$('mSchSt'+i).value.split(':');p.append('sch'+i+'StartH',parseInt(st[0]||0));p.append('sch'+i+'StartM',parseInt(st[1]||0));
    const sp=$('mSchSp'+i).value.split(':');p.append('sch'+i+'StopH',parseInt(sp[0]||0));p.append('sch'+i+'StopM',parseInt(sp[1]||0));
    let days=0;document.querySelectorAll('.sch-days[data-i="'+i+'"] .sch-day.active').forEach(c=>days|=parseInt(c.dataset.bit));
    p.append('sch'+i+'Days',days||0x7F);
  }
  try{
    const r=await fetch('/settings/api?'+p.toString(),{method:'POST'});
    if(!r.ok)throw 0;
    closeSchModal();feed('✓ Schedules saved','good');refresh();
  }catch(e){feed('Could not save schedules.','bad')}
};

function plainMsg(t){
  const m=String(t||'');
  if(m.indexOf('BLOCKED: active trip')>=0)return 'Start blocked — clear the safety stop first.';
  if(m.indexOf('BLOCKED: interlock')>=0)return 'Start blocked — wait until the pump is ready.';
  if(m.indexOf('BLOCKED: min run time')>=0)return 'Wait a little longer — the pump has not run long enough yet.';
  if(m.indexOf('BLOCKED: pump control is off')>=0)return 'Pump control is off. Switch the mode on to start.';
  if(m==='OK')return 'Done.';
  if(m==='Starting')return 'Starting the pump…';
  if(m==='Stopping')return 'Stopping the pump…';
  if(m==='Trips reset')return 'Safety stop cleared. You can start again.';
  if(m==='Power ON')return 'Pump control is on.';
  if(m==='Power OFF')return 'Pump control is off.';
  if(m.indexOf('Rebooting')>=0)return 'Restarting the controller…';
  if(m.indexOf('Flash cleared')>=0)return 'History cleared. Restarting the controller…';
  if(m.indexOf('WiFi credentials cleared')>=0)return 'WiFi details cleared.';
  if(m.indexOf('WiFi credentials saved')>=0)return 'WiFi details saved.';
  return m;
}
function feed(m,cls){const el=$('msg');el.textContent=m;el.className='floating-msg '+(cls||'info');el.style.display='block';clearTimeout(feed._t);feed._t=setTimeout(()=>{el.style.display='none'},6000)}
function doAct(a){return fetch('/control?action='+a).then(r=>r.text()).then(m=>{feed(plainMsg(m),m.indexOf('OK')>=0?'good':(m.indexOf('BLOCKED')>=0?'bad':'info'));window.scrollTo({top:0,behavior:'smooth'});setTimeout(refresh,300)}).catch(()=>feed('Could not reach the controller. Please try again.','bad'))}
$('btnStart').onclick=()=>doAct('start');
$('btnStop').onclick=()=>doAct('stop');
function resetPrompt(){
  const s=S||{},names=String(s.tripNames||'').split(' ').filter(function(n){return n&&n!=='NONE'&&n!=='PERMANENT'});
  const lines=names.map(function(n){return RESET_CHECKS[n]||'The pump stopped. Check why it stopped.'});
  if(s.permanentLockout)lines.push('It failed to start again and again. Check the switch, fuse and wires.');
  if(!lines.length)lines.push('The pump stopped. Check why it stopped.');
  return 'The pump stopped because:\n\n• '+lines.join('\n• ')+'\n\nDid you check this?\nOK = yes, reset and allow starting.\nCancel = no, keep it stopped.';
}
$('btnReset').onclick=()=>{if(confirm(resetPrompt()))doAct('reset')};

function fmtCountdown(sec){if(!sec||sec<=0)return'not scheduled';const m=Math.floor(sec/60),s=sec%60;return(m?m+'m ':'')+s+'s'}
let S={},pollTime=0,prevCtPending=0;
function showCtAsk(){const d=$('ctAsk');if(d.classList.contains('on'))return;d.classList.add('on');d.setAttribute('aria-hidden','false');document.body.classList.add('ct-open');const b=$('ctConnected');if(b&&b.focus)b.focus()}
function hideCtAsk(){const d=$('ctAsk');d.classList.remove('on');d.setAttribute('aria-hidden','true');document.body.classList.remove('ct-open')}
function answerCt(ans){const d=$('ctAsk');if(!d.classList.contains('on'))return;hideCtAsk();fetch('/settings/api?ctAnswer='+ans).catch(function(){}).then(function(){refresh()})}
$('ctConnected').onclick=function(){answerCt('connected')};
$('ctMissing').onclick=function(){answerCt('missing')};
function calcTimers(o){
  const now=o.sMs||0;
  o.minRunLeft=o.minRunEnd>0?Math.max(0,Math.ceil((o.minRunEnd-now)/1000)):0;
  o.minOffLeft=o.minOffEnd>0?Math.max(0,Math.ceil((o.minOffEnd-now)/1000)):0;
  o.startFailBlock=o.sfBlockEnd>0?Math.max(0,Math.ceil((o.sfBlockEnd-now)/1000)):0;
  o.voltageLockLeft=o.vLockEnd>0?Math.max(0,Math.ceil((o.vLockEnd-now)/1000)):0;
  o.autoRetryIn=o.arAt>0?Math.max(0,Math.ceil((o.arAt-now)/1000)):0;
  o.maxRunTimeLeft=o.maxRunTimeEnd>0?Math.max(0,Math.ceil((o.maxRunTimeEnd-now)/1000)):0;
  return o;
}

async function refresh(){
  try{
    const s=await(await fetch('/status')).json();
    S=s;pollTime=Date.now();calcTimers(s);
    $('subLine').textContent='Version '+s.version+(s.mock?'':' · '+(s.rssi>-80?'signal good':'signal weak'));
    $('testBanner').classList.toggle('on',s.mock);
    setSchUI(s.scheduleEnabled===1||s.pumpMode===2,s.schEnabledCount||0,s.schTotal||3);

    const meterOk=!!(s.pzemValid||s.mock);
    const ctOk=meterOk&&s.ctMissing!==1;
    const pb=$('protBar'),ps=$('protState'),pr=$('protReason');
    if(ctOk){
      pb.className='prot-bar prot-ok';ps.textContent='Active';pr.innerHTML='';
    }else{
      pb.className='prot-bar prot-inact';ps.textContent='Inactive';
      const why=!meterOk?'Meter not available':'CT not connected';
      const tip=!meterOk?'Power meter is not responding. Voltage, overload, and dry-run protections are inactive.':'Current clamp (CT) is not connected. Overload and dry-run protections are inactive.';
      pr.innerHTML=why+'<span class="info-tip">ⓘ<span class="tip">'+tip+'</span></span>';
    }

    let vClass='j-na',cClass='j-na',wClass='j-na',pClass='j-na';
    if(meterOk){
      const v=s.voltage;
      vClass=v<190||v>250?'j-crit':v<195||v>245?'j-warn':'j-normal';
    }
    if(ctOk){
      const c=s.current,w=s.power,pf=s.pf;
      cClass=c>12?'j-crit':c>10?'j-warn':'j-normal';
      wClass=w>2600?'j-crit':w>2000?'j-warn':'j-normal';
      pClass=c<=0.5?'j-off':(pf<0.6?'j-crit':pf<0.85?'j-warn':'j-normal');
    }
    $('gvVolt').textContent=meterOk?s.voltage.toFixed(0):'NA';
    $('gvCurr').textContent=ctOk?s.current.toFixed(1):'NA';
    $('gvPwr').textContent=ctOk?s.power.toFixed(0):'NA';
    $('gvPf').textContent=ctOk?(s.current>0.5?s.pf.toFixed(2):'--'):'NA';
    const el=s.runElapsed||0;const eh=Math.floor(el/3600),em=Math.floor((el%3600)/60);
    $('gvTimer').textContent=(s.pumpState==='RUNNING'||s.pumpState==='STARTING')?(eh?eh+'h'+String(em).padStart(2,'0')+'m':em+'m'):'--';
    $('gVolt').className='jewel volt '+vClass;
    $('gCurr').className='jewel curr '+cClass;
    $('gPwr').className='jewel pwr '+wClass;
    $('gPf').className='jewel pf '+pClass;
    $('gTimer').className='jewel timer '+((s.pumpState==='RUNNING'||s.pumpState==='STARTING')?'j-normal':'j-off');

    const big=$('statusBig'),plain=$('statusPlain'),wrap=$('heroWrap'),icon=$('statusIcon');
    const sc=s.statusCode,scTip=(sc>0&&sc<27)?'<span class="info-tip">ⓘ<span class="tip">'+(CODE_TIP[sc]||'')+'</span></span>':'';
    if(s.pumpState==='RUNNING'){big.className='hero-status ok';big.innerHTML=(CODE_LBL[sc]||'Running')+scTip;wrap.className='hero ring-ok';icon.textContent='⚡';plain.textContent='Running normally.'}
    else if(s.pumpState==='STARTING'){big.className='hero-status ok';big.innerHTML=(CODE_LBL[sc]||'Starting')+scTip;wrap.className='hero ring-ok';icon.textContent='🔄';plain.textContent='Starting…'}
    else if(s.pumpState==='TRIPPED'){const ctHide=s.ctMissing===1&&(sc===20||sc===21||sc===25);big.className='hero-status alarm';big.innerHTML=(ctHide?'Safety stop active':(CODE_LBL[sc]||'Safety stop active'))+(ctHide?'':scTip);wrap.className='hero ring-alarm';icon.textContent='⚠\uFE0E';
      const names=(s.tripNames||'').split(' ').filter(n=>n&&!(s.ctMissing===1&&isCurrentTrip(n)));const lines=names.map(n=>TRIP_PLAIN[n]||n).filter(Boolean);
       plain.textContent=(s.permanentLockout?s.fastFaultCount+' failed starts — the pump is locked. Press Reset.':(lines.length?'Stopped for safety: '+lines.join('; ')+'. Press Reset, then Start.':(s.ctMissing===1?'Stopped for safety. Press Reset, then Start.':'Stopped for safety: a problem. Press Reset, then Start.')))}
    else{big.className='hero-status stop';big.textContent='Stopped';wrap.className='hero ring-stop';icon.textContent='⏸\uFE0E';
      plain.textContent=s.maxRunTimeStop?'Stopped because the run time finished.':(!s.pzemValid&&!s.mock)?'Pump is idle. No power meter was found.':'Pump is idle.'}

    updateHeroTags(s);
    updateReasonPanel(s);

    refreshButtons(s);
    if(s.ctCheckPending===1){
      if(prevCtPending!==1){prevCtPending=1;showCtAsk()}
    }else{prevCtPending=0;hideCtAsk()}
  }catch(e){$('statusPlain').textContent='Cannot reach the controller — trying again…';setBtn($('btnStart'),true,'Cannot connect','');setBtn($('btnStop'),true,'Cannot connect','')}
}

function setBtn(btn,disabled,label,cnt){btn.disabled=!!disabled;btn.firstChild.textContent=label;const c=btn.querySelector('.act-sub');c.textContent=cnt||'';btn.setAttribute('aria-label',label+(cnt?' — '+cnt:''))}
function fmtSec(sec){if(!sec||sec<=0)return'';if(sec>=60)return Math.floor(sec/60)+'m '+(sec%60)+'s';return sec+'s'}

function refreshButtons(s){
  const running=s.pumpState==='RUNNING',starting=s.pumpState==='STARTING',stopping=s.pumpState==='STOPPING',tripped=s.pumpState==='TRIPPED';
  let startMsg='',startCnt='';
  if(tripped||s.trips||s.permanentLockout){startMsg='Start';startCnt='Reset first'}
  else if(starting){startMsg='Starting'}else if(stopping){startMsg='Wait'}
  else if(running){startMsg='Running'}
  else if(s.minOffLeft>0){startMsg='Wait';startCnt='Ready in '+fmtSec(s.minOffLeft)}
  else if(s.startFailBlock>0){startMsg='Wait';startCnt='Try in '+fmtSec(s.startFailBlock)}
  else if(s.voltageLockLeft>0){startMsg='Wait';startCnt='Voltage unsafe'}
  else if(s.voltageStatus==='CRITICAL'){startMsg='Start';startCnt='Voltage unsafe'}
  setBtn($('btnStart'),startMsg!=='',startMsg||'Start',startCnt);
  $('btnStart').title=(startCnt==='Reset first')?'Safety stop active — press Reset first, then Start':'';
  let stopMsg='',stopCnt='',stopDisabled=true;
  if(stopping){stopMsg='Stopping'}else if(running){if(s.minRunLeft>0){stopMsg='Wait';stopCnt='Ready in '+fmtSec(s.minRunLeft)}else{stopMsg='Stop';stopDisabled=false}}
  else if(starting){stopMsg='Stopping'}else if(tripped){stopMsg='Stop';stopCnt='Safety stop active'}else{stopMsg='Stop';stopCnt=''}
  setBtn($('btnStop'),stopDisabled,stopMsg,stopCnt);
  const resetNeeded=(tripped||!!s.trips||!!s.permanentLockout);
  const resetBtn=$('btnReset');
  resetBtn.hidden=!resetNeeded;
  setBtn(resetBtn,!resetNeeded,'Reset','');
}
function updateHeroTags(s){
  const tags=[];
  if(!s.pzemValid&&!s.mock)tags.push('<span class="hero-tag ht-meter">No readings <span class="info-tip">ⓘ<span class="tip">The power meter is not responding. Check the wiring.</span></span></span>');
  else if(s.voltageStatus&&s.voltageStatus!=='NORMAL'){
    const cls=s.voltageStatus==='CRITICAL'?'ht-maxrun':'ht-retry';
    const lbl=s.voltageStatus==='CRITICAL'?'Voltage unsafe':'Voltage high';
    tags.push('<span class="hero-tag '+cls+'">'+lbl+'</span>');
  }
  if(s.scheduleActive)tags.push('<span class="hero-tag ht-sch">On schedule</span>');
  if(s.tripBehavior)tags.push('<span class="hero-tag ht-retry">Auto-retry armed</span>');
  if(s.maxRunTimeStop)tags.push('<span class="hero-tag ht-maxrun">Run time finished</span>');
  $('heroTags').innerHTML=tags.join('');
  applyTip();
}
function updateReasonPanel(s){
  const rp=$('reasonPanel');
  if(s.autoRetryIn<=0&&!s.permanentLockout){rp.classList.remove('on');return}
  rp.classList.add('on');
  var names=(s.tripNames||'').split(' ').filter(function(n){return n&&n!=='NONE'&&!(s.ctMissing===1&&isCurrentTrip(n))});
  var reasons=names.map(function(n){return TRIP_PLAIN[n]||n});
  var reasonText=reasons.length?reasons.join('; '):'The pump was stopped for safety';
  if(s.permanentLockout){
    $('reasonBanner').className='reason-banner rb-danger';
    $('reasonBanner').textContent=s.fastFaultCount+' failed starts — the pump is locked';
    $('reasonDetail').textContent='The same problem happened again and again, so the pump will not start by itself.';
    $('reasonAction').textContent='Fix the problem, then press Reset.';
  }else if(s.autoRetryIn>0){
    $('reasonBanner').className='reason-banner rb-warn';
    $('reasonBanner').textContent=reasonText;
    $('reasonDetail').textContent='Will try again in '+fmtCountdown(s.autoRetryIn)+' (try '+(s.retryCount+1)+' of '+s.maxRetries+')';
    $('reasonAction').textContent='Press Reset to try now, or wait.';
  }else{
    $('reasonBanner').className='reason-banner rb-warn';
    $('reasonBanner').textContent=reasonText;
    $('reasonDetail').textContent='No automatic restart is planned.';
    $('reasonAction').textContent='Check the problem, then press Reset.';
  }
}
function tickLocal(){
  if(!S.sMs)return;
  const L=Object.assign({},S);
  L.sMs=S.sMs+(Date.now()-pollTime);
  calcTimers(L);
  refreshButtons(L);updateHeroTags(L);updateReasonPanel(L);
}
setInterval(refresh,3000);refresh();setInterval(tickLocal,1000);
document.addEventListener('touchstart',function(e){var t=e.target.closest?e.target.closest('.info-tip'):null;if(t){e.preventDefault();var tips=document.querySelectorAll('.info-tip');for(var i=0;i<tips.length;i++){if(tips[i]===t){openTipIdx=(openTipIdx===i)?-1:i;break}}applyTip()}else{openTipIdx=-1;applyTip()}},{passive:false});
document.addEventListener('click',function(e){if(!(e.target.closest&&e.target.closest('.info-tip'))){openTipIdx=-1;applyTip()}});
$('timerInfo').addEventListener('click',function(e){
  e.stopPropagation();
  var ml=S.maxRunTime||0;
  var txt=ml>0?('Max run time: '+Math.floor(ml/3600)+'h '+Math.floor((ml%3600)/60)+'m'):'Max run time: disabled';
  var tip=document.createElement('div');
  tip.className='timer-popup';
  tip.innerHTML=txt;
  tip.style.cssText='position:fixed;bottom:25%;left:50%;transform:translateX(-50%);background:#1e293b;color:#f1f5f9;padding:10px 16px;border-radius:10px;font-size:12px;font-weight:600;z-index:100;white-space:nowrap;box-shadow:0 4px 14px rgba(0,0,0,.2)';
  document.body.appendChild(tip);
  setTimeout(function(){if(tip.parentNode)tip.parentNode.removeChild(tip)},3000);
  document.addEventListener('click',function h(){if(tip.parentNode)tip.parentNode.removeChild(tip);document.removeEventListener('click',h)});
});
</script>
</body>
</html>
)rawliteral";

// ============================================
// DASHBOARD PAGE (/dashboard)
// ============================================
const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>motorESP - Dashboard</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Ctext y='.9em' font-size='90'%3E💧%3C/text%3E%3C/svg%3E">
<script src="/lib/chartjs/chart.umd.min.js"></script>
<script src="/lib/hammerjs/hammer.min.js"></script>
<script src="/lib/chartjs-plugin-zoom/chartjs-plugin-zoom.min.js"></script>
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:ui-sans-serif,system-ui,'Segoe UI Variable','Segoe UI',sans-serif;background:radial-gradient(800px 360px at 8% -8%,rgba(15,118,110,.13),transparent 62%),radial-gradient(680px 360px at 105% 4%,rgba(14,116,144,.11),transparent 60%),#eef3f5;color:#10202c;min-height:100dvh}
.container{max-width:980px;margin:0 auto;padding:16px;padding-bottom:70px}
.hdr{display:flex;align-items:center;justify-content:space-between;padding:14px 0;margin-bottom:12px}
.hdr-left{display:flex;align-items:center;gap:10px}
.hdr-logo{width:40px;height:40px;background:linear-gradient(135deg,#3b82f6,#06b6d4);border-radius:12px;display:flex;align-items:center;justify-content:center;font-size:20px;box-shadow:0 2px 8px rgba(59,130,246,.3)}
.hdr h1{font-size:17px;font-weight:700;color:#0f172a}
.hdr-right{display:flex;align-items:center;gap:8px;font-size:12px;color:#64748b}
.hdr-right select{font-size:12px;padding:4px 8px;border:1px solid #e2e8f0;border-radius:8px;background:#fff}
.card{background:#fff;border:1px solid #e2e8f0;border-radius:14px;padding:16px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.04)}
.card h6{margin:0 0 8px;font-weight:700;color:#334155;font-size:13px}
.banner-test{background:#fff7ed;border:1px solid #fed7aa;color:#9a3412;border-radius:10px;padding:9px 12px;font-weight:700;font-size:12px;margin-bottom:12px;text-align:center}
.numerics{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.numerics.stale .num-card{opacity:.45;transition:opacity .3s}
@media(min-width:640px){.numerics{grid-template-columns:repeat(6,1fr)}}
.num-card{background:#f8fafc;padding:12px 6px;border-radius:10px;text-align:center;border:1px solid #f1f5f9}
.num-label{font-size:10px;color:#64748b;font-weight:600;text-transform:uppercase;letter-spacing:.5px}
.num-value{font-size:22px;font-weight:800;color:#0f172a;font-variant-numeric:tabular-nums}
.badge{padding:5px 12px;border-radius:20px;font-size:11px;font-weight:700;text-transform:uppercase;letter-spacing:.3px}
.badge-running{background:#dcfce7;color:#166534}
.badge-stopped{background:#f1f5f9;color:#475569}
.badge-tripped{background:#fee2e2;color:#991b1b}
.chart-box{height:350px;position:relative}
.voltage-status{padding:4px 10px;border-radius:12px;font-weight:700;font-size:11px}
.vs-normal{background:#dcfce7;color:#166534}
.vs-none{background:#f1f5f9;color:#64748b}
.vs-warning{background:#fef3c7;color:#92400e}
.vs-critical{background:#fee2e2;color:#991b1b}
.hist{font-size:12px;color:#64748b}
.hint{font-size:11px;color:#64748b;text-align:center;margin-top:8px}
.tab-bar{position:fixed;bottom:0;left:0;right:0;background:#fff;display:flex;border-top:1px solid #e2e8f0;z-index:10;box-shadow:0 -2px 10px rgba(0,0,0,.04);padding-bottom:env(safe-area-inset-bottom,0)}
.tab-bar a{flex:1;display:flex;flex-direction:column;align-items:center;padding:10px 0 8px;text-decoration:none;color:#94a3b8;font-size:10px;font-weight:600;gap:3px;position:relative;transition:color .15s}
.tab-bar a.active{color:#0f766e}
.tab-bar a.active::before{content:'';position:absolute;top:0;left:25%;right:25%;height:2px;background:#0f766e;border-radius:0 0 2px 2px}
.tab-bar a:active{opacity:.7}
.tab-bar svg{width:20px;height:20px;stroke-width:2;stroke:currentColor;fill:none;flex-shrink:0}
.offline-toast{position:fixed;top:56px;left:50%;transform:translateX(-50%);background:#9a3412;color:#fff;padding:6px 14px;border-radius:10px;font-size:11px;font-weight:700;z-index:99;display:none;max-width:calc(100vw - 24px);box-shadow:0 8px 20px -8px rgba(154,52,18,.85)}
.boot-row{display:flex;gap:8px;align-items:center;margin-bottom:10px}
.boot-row select{flex:1;padding:8px 10px;border:1px solid #e2e8f0;border-radius:10px;font-size:13px;background:#fff}
.boot-row button{padding:8px 12px;border:1px solid #e2e8f0;border-radius:10px;background:#fff;font-size:13px;cursor:pointer;white-space:nowrap;color:#475569}
.boot-row button:active{background:#f1f5f9}
.chart-hdr{display:flex;justify-content:space-between;align-items:center;margin-bottom:6px}
.chart-hdr h6{margin:0}
.chart-hdr button{padding:4px 10px;border:1px solid #e2e8f0;border-radius:8px;background:#fff;font-size:11px;cursor:pointer;color:#475569}
.chart-label{font-size:10px;color:#64748b;text-align:center;margin-top:4px}
</style>
</head>
<body>
<div class="container">
  <div class="hdr">
    <div class="hdr-left">
      <div class="hdr-logo">💧</div>
      <h1>Dashboard</h1>
    </div>
    <div class="hdr-right">
      <span>Refresh</span>
      <select id="pollSel"><option value="5000">5s</option><option value="3000">3s</option><option value="2000">2s</option><option value="1000">1s</option></select>
    </div>
  </div>

  <div id="testBanner" class="banner-test" style="display:none">Test readings are ON</div>

  <div class="card">
    <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;flex-wrap:wrap;gap:6px">
      <div style="display:flex;gap:6px;align-items:center;flex-wrap:wrap">
        <span id="stateBadge" class="badge badge-stopped">Off</span>
        <span id="tripBadge" class="badge badge-tripped" style="display:none">Safety stop</span>
        <span id="voltageStatus" class="voltage-status vs-normal">Voltage OK</span>
      </div>
      <span class="hist">Controller on for <b id="uptime">--</b> · <span id="lastUpd">—</span></span>
    </div>
    <div class="numerics">
      <div class="num-card" title="Voltage of the mains supply"><div class="num-label">Volts</div><div class="num-value"><span id="nVolt">--</span></div></div>
      <div class="num-card"><div class="num-label">Current draw</div><div class="num-value"><span id="nCur">--</span></div></div>
      <div class="num-card"><div class="num-label">Power used</div><div class="num-value"><span id="nPow">--</span></div></div>
      <div class="num-card"><div class="num-label">Electricity used</div><div class="num-value"><span id="nEn">--</span></div></div>
      <div class="num-card"><div class="num-label">Supply rate</div><div class="num-value"><span id="nHz">--</span></div></div>
      <div class="num-card"><div class="num-label">Power quality</div><div class="num-value"><span id="nPF">--</span></div><div id="pfHint" style="display:none;font-size:10px;color:#94a3b8;margin-top:2px">Shown while the pump is drawing power</div></div>
    </div>
    <div class="hint" id="dashMeterHint" style="display:none">No power meter was found. Turn on test readings in Settings.</div>
  </div>

  <div class="card">
    <div class="boot-row">
      <select id="bootSel"><option value="0">This session</option></select>
      <button onclick="loadBootData()">Load</button>
    </div>
    <div class="chart-hdr"><h6>Power &amp; Current</h6><button onclick="chartMain&&chartMain.resetZoom()">Reset zoom</button></div>
    <div class="chart-box"><canvas id="chartMain"></canvas></div>
    <div class="chart-label" id="chartLabel">Loading…</div>
  </div>

  <nav class="tab-bar">
    <a href="/"><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 11-11.31 0z"/></svg>Control</a>
    <a href="/dashboard" class="active"><svg viewBox="0 0 24 24"><line x1="18" y1="20" x2="18" y2="10"/><line x1="12" y1="20" x2="12" y2="4"/><line x1="6" y1="20" x2="6" y2="14"/></svg>Dashboard</a>
    <a href="/settings"><svg viewBox="0 0 24 24"><line x1="4" y1="21" x2="4" y2="3"/><line x1="12" y1="21" x2="12" y2="3"/><line x1="20" y1="21" x2="20" y2="3"/><line x1="1" y1="14" x2="7" y2="14"/><line x1="17" y1="16" x2="23" y2="16"/></svg>Settings</a>
    <a href="/data"><svg viewBox="0 0 24 24"><path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/><polyline points="14,2 14,8 20,8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>Data</a>
  </nav>
</div>

<div class="offline-toast" id="offlineToast">⚠ offline — retrying…</div>

<script>
const $=id=>document.getElementById(id);
let _offlineEl=null,_offlineT=null;
(function(){_offlineEl=$('offlineToast');const of=window.fetch;window.fetch=function(){const p=of.apply(this,arguments);p.then(()=>{if(_offlineEl)_offlineEl.style.display='none';if(_offlineT){clearTimeout(_offlineT);_offlineT=null}}).catch(()=>{if(_offlineEl){_offlineEl.style.display='block';if(_offlineT)clearTimeout(_offlineT);_offlineT=setTimeout(()=>{if(_offlineEl)_offlineEl.style.display='none'},8000)}});return p}})();

function hexToBytes(h){const b=[];for(let i=0;i<h.length;i+=2)b.push(parseInt(h.substr(i,2),16));return b}

const pollSel=$('pollSel');
let chartMain,selectedBoot=0,livePower=[],liveCurrent=[],liveVoltage=[],liveTimestamps=[];

function createChart(){
  if(typeof Chart==='undefined')return null;
  return new Chart($('chartMain'),{type:'line',data:{labels:[],datasets:[
    {label:'Voltage (V)',data:[],borderColor:'#f59e0b',backgroundColor:'transparent',fill:false,borderWidth:2,pointRadius:0,tension:.3,yAxisID:'yVolt',order:3},
    {label:'Power (W)',data:[],borderColor:'#3b82f6',backgroundColor:'transparent',fill:false,borderWidth:2,pointRadius:0,tension:.3,yAxisID:'yPower',order:2},
    {label:'Current (A)',data:[],borderColor:'#22c55e',backgroundColor:'transparent',fill:false,borderWidth:2,pointRadius:0,tension:.3,yAxisID:'yCurrent',order:1}
  ]},options:{animation:false,responsive:true,maintainAspectRatio:false,interaction:{intersect:false,mode:'index'},
    layout:{padding:{left:0,right:0}},
    plugins:{legend:{position:'top',labels:{boxWidth:12,padding:8,font:{size:10,weight:'600'}}},
      tooltip:{callbacks:{label:function(c){return c.dataset.label+': '+c.parsed.y.toFixed(c.datasetIndex===0?0:c.datasetIndex===1?0:2)}}},
      zoom:{pan:{enabled:true,mode:'x'},zoom:{wheel:{enabled:true},pinch:{enabled:true},drag:{enabled:false},mode:'x'}}},
    scales:{x:{display:true, ticks:{maxRotation:45,font:{size:9},maxTicksLimit:10,autoSkip:true}},
      yVolt:{type:'linear',position:'left',beginAtZero:false,grid:{color:'rgba(0,0,0,.05)'},ticks:{font:{size:10},callback:function(v){return v.toFixed(0)+'V'}}},
      yPower:{type:'linear',position:'right',beginAtZero:true,grid:{drawOnChartArea:false},ticks:{font:{size:10}}},
      yCurrent:{type:'linear',position:'right',offset:true,beginAtZero:true,grid:{drawOnChartArea:false},ticks:{font:{size:10}}}}}});
}
chartMain=createChart();

function updateChart(powers,currents,label,timestamps,voltages){
  if(!chartMain)return;
  const n=Math.max(powers.length,currents.length,voltages?voltages.length:0);
  const labels=timestamps?timestamps.map(t=>{const d=new Date(t);return d.getHours().toString().padStart(2,'0')+':'+d.getMinutes().toString().padStart(2,'0')}):Array.from({length:n},(_,i)=>i);
  if(voltages&&voltages.length){
    const mn=Math.min(...voltages),mx=Math.max(...voltages);
    const pad=Math.max(5,Math.ceil((mx-mn)/2));
    chartMain.options.scales.yVolt.suggestedMin=mn-pad;
    chartMain.options.scales.yVolt.suggestedMax=mx+pad;
  }
  chartMain.data.labels=labels;
  chartMain.data.datasets[0].data=voltages||[];
  chartMain.data.datasets[1].data=powers;
  chartMain.data.datasets[2].data=currents;
  chartMain.update('none');
  if($('chartLabel'))$('chartLabel').textContent=label||'';
}

function decodeLogs(hex,bootFilter){
  const raw=hexToBytes(hex),powers=[],currents=[];
  for(let i=0;i+11<=raw.length;i+=11){
    const b=raw.slice(i,i+11);
    const boot=b[10];
    if(bootFilter!==undefined&&boot!==bootFilter)continue;
    const t=b[0]|(b[1]<<8)|(b[2]<<16)|(b[3]<<24);
    const v=200+b[4];
    const a=(b[5]|(b[6]<<8))/10;
    const pf=b[8];
    if(pf>=254)continue;
    powers.push(Math.round(v*a));
    currents.push(parseFloat(a.toFixed(1)));
  }
  return{powers,currents};
}

const MAX_BOOT_ENTRIES = 2000;  // cap total entries fetched per boot — keeps page size at 200, prevents runaway

async function fetchBootLogs(bootId,count,bootStartMs){
  let all=[],cursorT=0;
  const maxPages=Math.ceil(MAX_BOOT_ENTRIES/count);
  for(let page=0;page<maxPages && all.length<MAX_BOOT_ENTRIES;page++){
    let url='/data/api?count='+count+'&dir=fromboot&boot='+bootId;
    if(cursorT>0)url+='&time='+cursorT;
    const d=await(await fetch(url)).json();
    if(!d.logs||!d.sentCount)break;
    const raw=hexToBytes(d.logs);
    let lastT=0,matched=0;
    for(let i=0;i+11<=raw.length && all.length<MAX_BOOT_ENTRIES;i+=11){
      const b=raw.slice(i,i+11);
      const t=b[0]|(b[1]<<8)|(b[2]<<16)|(b[3]<<24);
      const boot=b[10];
      if(boot===bootId&&b[8]<254){all.push({t,b});matched++}
      lastT=t;
    }
    cursorT=lastT;
    if(d.sentCount<count||!matched)break;
  }
  all.sort((a,b)=>a.t-b.t);
  const powers=[],currents=[],voltages=[],timestamps=[];
  for(const e of all){
    const v=200+e.b[4];
    const a=(e.b[5]|(e.b[6]<<8))/10;
    powers.push(Math.round(v*a));
    currents.push(parseFloat(a.toFixed(1)));
    voltages.push(v);
    if(bootStartMs)timestamps.push(bootStartMs+e.t*1000);
  }
  return{powers,currents,voltages,timestamps,total:all.length};
}

function fmtDur(s){if(!s)return'';const h=Math.floor(s/3600),m=Math.floor((s%3600)/60);return(h?h+'h ':'')+m+'m'}
function fmtWh(w){return (w/1000).toFixed(2)+' units'}
async function discoverBoots(){
  try{
    const d=await(await fetch('/data/boots')).json();
    const sel=$('bootSel');
    while(sel.options.length>1)sel.remove(1);
    (d.boots||[]).slice().reverse().forEach(b=>{
      const o=document.createElement('option');o.value=b.id;
      o.textContent='Session '+b.id+' — ran '+fmtDur(b.duration)+' · '+fmtWh(b.totalWh);
      sel.appendChild(o);
    });
  }catch(e){}
}

async function loadBootData(){
  const sel=$('bootSel'),bootId=parseInt(sel.value);
  if(!bootId){
    selectedBoot=0;
    let cur=0;
    try{const d=await(await fetch('/data/boots')).json();cur=d.currentBoot||0}catch(e){}
    try{
      const opt=[...sel.options].find(o=>+o.value===cur);
      let bootStartMs=Date.now();
      if(opt){const m=opt.textContent.match(/(\d+)h\s*(\d+)m/);if(m){const h=+m[1]||0,n=+m[2]||0;bootStartMs=Date.now()-((h*3600+n*60)*1000)}}
      const r=await fetchBootLogs(cur,200,bootStartMs);
      livePower=r.powers.slice();liveCurrent=r.currents.slice();liveVoltage=r.voltages.slice();liveTimestamps=r.timestamps.slice();
      updateChart(livePower,liveCurrent,'This session (live) — '+livePower.length+' readings',liveTimestamps,liveVoltage);
    }catch(e){livePower=[];liveCurrent=[];liveVoltage=[];liveTimestamps=[];updateChart([],[],'Live — waiting for data…')}
    return;
  }
  selectedBoot=bootId;
  if($('chartLabel'))$('chartLabel').textContent='Loading session '+bootId+'…';
  try{
    const opt=[...sel.options].find(o=>o.value==bootId);
    const durMs=(opt?opt.textContent.match(/(\d+)h\s*(\d+)m/):null)||[];
    const h=parseInt(durMs[1])||0,m=parseInt(durMs[2])||0;
    const bootDurMs=(h*3600+m*60)*1000;
    const st=await(await fetch('/status')).json();
    const serverNowMs=st.timeValid?st.timeUnix*1000:Date.now();
    const bootStartMs=serverNowMs-bootDurMs;
    const r=await fetchBootLogs(bootId,200,bootStartMs);
    updateChart(r.powers,r.currents,'Session '+bootId+' — '+r.total+' readings',r.timestamps,r.voltages);
  }catch(e){if($('chartLabel'))$('chartLabel').textContent='Could not load session '+bootId}
}
$('bootSel').addEventListener('change',loadBootData);

async function refresh(){
  try{
    const s=await(await fetch('/status')).json();
    $('testBanner').style.display=s.mock?'block':'none';
    if(s.pzemValid||s.mock){$('nVolt').textContent=s.voltage.toFixed(0);$('nCur').textContent=s.current.toFixed(1);$('nPow').textContent=s.power.toFixed(0)+' W';$('nHz').textContent=s.frequency.toFixed(1);$('nPF').textContent=s.current>.5?s.pf.toFixed(2):'--';$('pfHint').style.display=s.current>.5?'none':'block';$('nEn').textContent=s.energyKwh.toFixed(2)+' units'}
    else{$('nVolt').textContent='--';$('nCur').textContent='--';$('nPow').textContent='--';$('nHz').textContent='--';$('nPF').textContent='--';$('nEn').textContent='--';$('pfHint').style.display='none'}
    $('uptime').textContent=fmtDur(s.uptimeSec)||'just started';const b=$('stateBadge');b.className='badge '+(s.pumpState==='RUNNING'?'badge-running':(s.pumpState==='TRIPPED'?'badge-tripped':'badge-stopped'));b.textContent={RUNNING:'Running',STARTING:'Starting',STOPPING:'Stopping',TRIPPED:'Safety stop',OFF:'Off'}[s.pumpState]||s.pumpState;$('tripBadge').style.display=s.trips?'inline-block':'none';
    const vs=$('voltageStatus');if(!s.pzemValid&&!s.mock){vs.className='voltage-status vs-none';vs.textContent='Meter offline'}else{vs.className='voltage-status '+({NORMAL:'vs-normal',WARNING:'vs-warning',CRITICAL:'vs-critical'}[s.voltageStatus]||'vs-normal');vs.textContent={NORMAL:'Voltage OK',WARNING:'Voltage high',CRITICAL:'Voltage unsafe'}[s.voltageStatus]||s.voltageStatus}
    $('dashMeterHint').style.display=(!s.pzemValid&&!s.mock)?'block':'none';
    if(!selectedBoot&&(s.pumpState==='RUNNING'||s.pumpState==='STARTING')){
      livePower.push(Math.round(s.power));liveCurrent.push(s.current);liveVoltage.push(s.voltage);liveTimestamps.push(Date.now());
      if(livePower.length>200){livePower.shift();liveCurrent.shift();liveVoltage.shift();liveTimestamps.shift()}
      updateChart(livePower,liveCurrent,'Live — '+livePower.length+' readings',liveTimestamps,liveVoltage);
    }
    lastGoodTs=new Date();document.querySelector('.numerics').classList.remove('stale');$('lastUpd').textContent='updated '+lastGoodTs.toLocaleTimeString()
  }catch(e){$('lastUpd').textContent=lastGoodTs?'⚠ Not updating — last good reading '+lastGoodTs.toLocaleTimeString()+' · cannot reach the controller':'Cannot reach the controller — trying again…';const n=document.querySelector('.numerics');if(n)n.classList.add('stale')}}
pollSel.addEventListener('change',()=>{clearInterval(window._ti);window._ti=setInterval(refresh,parseInt(pollSel.value))});
window._ti=setInterval(refresh,parseInt(pollSel.value));refresh();discoverBoots();loadBootData();
</script>
</body>
</html>
)rawliteral";

// ============================================
// SETTINGS PAGE (/settings)
// ============================================
const char SETTINGS_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>motorESP - Settings</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Ctext y='.9em' font-size='90'%3E💧%3C/text%3E%3C/svg%3E">
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:ui-sans-serif,system-ui,'Segoe UI Variable','Segoe UI',sans-serif;background:radial-gradient(800px 360px at 8% -8%,rgba(15,118,110,.13),transparent 62%),radial-gradient(680px 360px at 105% 4%,rgba(14,116,144,.11),transparent 60%),#eef3f5;color:#10202c;min-height:100dvh}
.container{max-width:640px;margin:0 auto;padding:16px;padding-bottom:70px}
.hdr{display:flex;align-items:center;gap:10px;padding:14px 0;margin-bottom:12px}
.hdr-logo{width:40px;height:40px;background:linear-gradient(135deg,#3b82f6,#06b6d4);border-radius:12px;display:flex;align-items:center;justify-content:center;font-size:20px;box-shadow:0 2px 8px rgba(59,130,246,.3)}
.hdr h1{font-size:17px;font-weight:700;color:#0f172a}

.sec{margin-bottom:16px}
.sec-hdr{display:flex;align-items:center;justify-content:space-between;padding:14px 16px;background:#fff;border:1px solid #e2e8f0;border-radius:14px;cursor:pointer;transition:all .15s;box-shadow:0 1px 3px rgba(0,0,0,.04);user-select:none;-webkit-user-select:none}
.sec-hdr:active{transform:scale(.98)}
.sec-hdr .sec-left{display:flex;align-items:center;gap:10px}
.sec-hdr .sec-icon{width:36px;height:36px;border-radius:10px;display:flex;align-items:center;justify-content:center;font-size:18px;flex-shrink:0}
.sec-hdr .sec-title{font-size:15px;font-weight:700;color:#0f172a}
.sec-hdr .sec-sub{font-size:11px;color:#64748b;margin-top:1px}
.sec-hdr .chevron{width:20px;height:20px;color:#94a3b8;transition:transform .2s;flex-shrink:0}
.sec.open .sec-hdr .chevron{transform:rotate(180deg)}
.sec-body{max-height:0;overflow:hidden;transition:max-height .3s ease}
.sec.open .sec-body{max-height:2000px}
.sec-inner{padding:4px 0 0}

.card{background:#fff;border:1px solid #e2e8f0;border-radius:14px;padding:16px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.04)}
.card h3{margin:0 0 4px;font-size:14px;color:#334155;font-weight:700}
.card .cardhelp{font-size:12px;color:#64748b;margin:0 0 12px;line-height:1.5}
.field{padding:10px 0;border-bottom:1px solid #f1f5f9}
.field:last-child{border-bottom:none}
.field label{font-size:14px;font-weight:700;color:#1e293b;display:block;margin-bottom:2px}
.field .help{font-size:12px;color:#64748b;line-height:1.45;margin:0 0 6px}
.field input,.field select{width:100%;padding:10px;border:1px solid #e2e8f0;border-radius:10px;font-size:15px;background:#fff;transition:border-color .15s}
.field input:focus,.field select:focus{outline:none;border-color:#3b82f6;box-shadow:0 0 0 3px rgba(59,130,246,.1)}
.field .unit-hint{font-size:11px;color:#94a3b8;margin-top:2px}
.check-row{display:flex;align-items:flex-start;gap:10px;padding:10px 0;border-bottom:1px solid #f1f5f9}
.check-row input{width:20px;height:20px;margin-top:1px;flex-shrink:0;accent-color:#3b82f6}
.check-row .ch-label{font-size:14px;font-weight:700;color:#1e293b}
.check-row .ch-help{font-size:12px;color:#64748b;line-height:1.4}
button.save{width:100%;padding:15px;background:linear-gradient(135deg,#3b82f6,#2563eb);color:#fff;border:none;border-radius:12px;font-size:16px;font-weight:700;cursor:pointer;box-shadow:0 4px 14px rgba(59,130,246,.25);transition:all .15s}
button.save:active{transform:scale(.98)}
button.danger-arm{box-shadow:0 0 0 3px #fca5a5;animation:pulse-red 1s infinite;font-weight:700}
@keyframes pulse-red{50%{opacity:.7}}
.msg{min-height:20px;font-size:13px;font-weight:700;text-align:center;margin-top:8px}
.msg.good{color:#16a34a}.msg.bad{color:#dc2626}
.time-row{display:flex;gap:10px;align-items:center}
.time-row input[type="time"]{flex:1;padding:10px;border:1px solid #e2e8f0;border-radius:10px;font-size:15px;background:#fff}
.time-row span{font-size:12px;color:#64748b;font-weight:600}
.days-row{display:flex;gap:4px;flex-wrap:wrap;margin-top:6px}
.day-chip{width:36px;height:36px;border-radius:50%;border:2px solid #e2e8f0;background:#fff;font-size:11px;font-weight:700;color:#94a3b8;display:flex;align-items:center;justify-content:center;cursor:pointer;transition:all .15s;user-select:none;-webkit-user-select:none}
.day-chip.active{background:#3b82f6;border-color:#3b82f6;color:#fff}
.day-chip:active{transform:scale(.9)}
.sch-hint{font-size:11px;color:#64748b;text-align:center;padding:8px;background:#f8fafc;border-radius:8px;margin-top:8px}
.sch-hint.warn{color:#92400e;background:#fef3c7;border:1px solid #fde68a}
.sch-overlap{font-size:11px;color:#92400e;background:#fef3c7;border:1px solid #fde68a;border-radius:8px;padding:6px 10px;margin-top:8px;text-align:center}
.banner-test{background:#fff7ed;border:1px solid #fed7aa;color:#9a3412;border-radius:10px;padding:9px 12px;font-weight:700;font-size:12px;margin-bottom:12px;text-align:center}
.tab-bar{position:fixed;bottom:0;left:0;right:0;background:#fff;display:flex;border-top:1px solid #e2e8f0;z-index:10;box-shadow:0 -2px 10px rgba(0,0,0,.04);padding-bottom:env(safe-area-inset-bottom,0)}
.tab-bar a{flex:1;display:flex;flex-direction:column;align-items:center;padding:10px 0 8px;text-decoration:none;color:#94a3b8;font-size:10px;font-weight:600;gap:3px;position:relative;transition:color .15s}
.tab-bar a.active{color:#0f766e}
.tab-bar a.active::before{content:'';position:absolute;top:0;left:25%;right:25%;height:2px;background:#0f766e;border-radius:0 0 2px 2px}
.tab-bar a:active{opacity:.7}
.tab-bar svg{width:20px;height:20px;stroke-width:2;stroke:currentColor;fill:none;flex-shrink:0}
.offline-toast{position:fixed;top:56px;left:50%;transform:translateX(-50%);background:#9a3412;color:#fff;padding:6px 14px;border-radius:10px;font-size:11px;font-weight:700;z-index:99;display:none;max-width:calc(100vw - 24px);box-shadow:0 8px 20px -8px rgba(154,52,18,.85)}
</style>
</head>
<body>
<div class="container">
  <div class="hdr"><div class="hdr-logo">⚙️</div><h1>Pump Settings</h1></div>
  <div id="testBanner" class="banner-test" style="display:none">Test readings are ON</div>

  <div class="sec" id="secBasic">
    <div class="sec-hdr" onclick="toggleSec('secBasic')">
      <div class="sec-left">
        <div class="sec-icon" style="background:#dcfce7;color:#166534"></div>
        <div><div class="sec-title">Main settings</div><div class="sec-sub">Safety stops &amp; test readings</div></div>
      </div>
      <svg class="chevron" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="6,9 12,15 18,9"/></svg>
    </div>
    <div class="sec-body"><div class="sec-inner">

      <div class="card" id="testCard">
        <h3>Try test readings</h3>
        <p class="cardhelp">Use pretend readings to check the safety stops without running the pump.</p>
        <div class="field"><label><input type="checkbox" id="cMock" style="width:auto;height:auto;transform:scale(1.3);margin-right:8px;vertical-align:middle"> Use test readings</label></div>
        <div class="field"><label for="cMockProfile">What should the readings show?</label><p class="help">Pick the situation you want to try.</p><div id="mockProfileHint" style="display:none;font-size:11px;color:#64748b">Turn on "Use test readings" above first.</div><select id="cMockProfile" disabled><option value="off">Pump off</option><option value="running">Running normally</option><option value="dryrun">Running dry</option><option value="oc">Drawing too much power</option></select></div>
      </div>

      <div class="card"><h3>Button-only mode</h3><p class="cardhelp">Use this when the clamp is missing or faulty.</p>
        <div class="field"><label><input type="checkbox" id="cCtMissing" style="width:auto;height:auto;transform:scale(1.3);margin-right:8px;vertical-align:middle"> Current clamp not connected</label><p class="help" style="margin-top:6px">The pump then starts and stops only by button. There is no automatic current-based protection.</p></div>
      </div>

      <div class="card"><h3>Overload Protection</h3><p class="cardhelp">Stops the pump when the motor draws too much current.</p>
        <div class="field"><label for="ocRunning">Normal current limit (A)</label><p class="help">Pump stops if current exceeds this for the delay period.</p><input type="number" id="ocRunning" step="0.1" min="5" max="50"><div class="unit-hint">e.g. 9.6A pump → set 12A</div></div>
        <div class="field"><label for="ocStartInstant">Start-up current limit (A)</label><p class="help">Instant spike threshold during start-up.</p><input type="number" id="ocStartInstant" min="20" max="100"></div>
        <div class="field"><label for="ocDelay">Confirm delay (s)</label><p class="help">Overload must last this long before stopping.</p><input type="number" id="ocDelay" min="1" max="30"></div>
      </div>

      <div class="card"><h3>No-Water Protection</h3><p class="cardhelp">Stops the pump when it runs dry.</p>
        <div class="field"><label for="dryRunCurrent">Dry-run current (A)</label><input type="number" id="dryRunCurrent" step="0.1" min="1" max="10"></div>
        <div class="field"><label for="dryRunPower">Dry-run power (W)</label><p class="help">Both current AND power must be low.</p><input type="number" id="dryRunPower" min="100" max="2000"></div>
        <div class="field"><label for="dryRunDelay">Confirm delay (s)</label><input type="number" id="dryRunDelay" min="1" max="300"></div>
        <div class="field"><label for="dryRunActivation">Wait after start (s)</label><p class="help">Protection activates after this delay.</p><input type="number" id="dryRunActivation" min="0" max="3600"></div>
      </div>

      <div class="card"><h3>Voltage Protection</h3><p class="cardhelp">Stops the pump on dangerous mains voltage.</p>
        <div class="field"><label for="voltOver">Over-voltage trip (V)</label><input type="number" id="voltOver" min="200" max="280"></div>
        <div class="field"><label for="voltUnder">Under-voltage stop (V)</label><input type="number" id="voltUnder" min="150" max="230"></div>
        <div class="field"><label for="voltWarn">High voltage warning (V)</label><input type="number" id="voltWarn" min="240" max="280"></div>
        <div class="field"><label for="voltCritical">Unsafe voltage (V)</label><input type="number" id="voltCritical" min="250" max="300"></div>
        <div class="field"><label for="voltageDelay">Confirm delay (s)</label><input type="number" id="voltageDelay" min="1" max="60"></div>
        <div class="field"><label for="voltageLockout">Voltage lockout (s)</label><input type="number" id="voltageLockout" min="0" max="3600"></div>
      </div>

      <div class="card"><h3>Max Run Time</h3><p class="cardhelp">Stops the pump after a set duration. 0 = disabled.</p>
        <div class="field"><label for="maxRunTime">Max run time (s)</label><p class="help">Pump stops automatically after this time. Default 10800s (3h).</p><input type="number" id="maxRunTime" min="0" max="86400" step="60"></div>
      </div>

    </div></div>
  </div>

  <div class="sec" id="secSchedule">
    <div class="sec-hdr" onclick="toggleSec('secSchedule')">
      <div class="sec-left">
        <div class="sec-icon" style="background:#dbeafe;color:#1e40af"></div>
        <div><div class="sec-title">Schedule</div><div class="sec-sub">Auto start/stop by time</div></div>
      </div>
      <svg class="chevron" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="6,9 12,15 18,9"/></svg>
    </div>
    <div class="sec-body"><div class="sec-inner">

      <div class="sch-hint" id="schTimeHint">⏳ Checking the time…</div>

      <div class="card" id="schCard0"><h3>Schedule 1</h3>
        <div class="field"><label><input type="checkbox" id="sch0Enabled" class="sch-cb" data-i="0" style="width:auto;height:auto;transform:scale(1.3);margin-right:8px;vertical-align:middle"> Enable</label></div>
        <div class="field"><label>Start time</label><div class="time-row"><input type="time" id="sch0Start" value="06:00"></div></div>
        <div class="field"><label>Stop time</label><div class="time-row"><input type="time" id="sch0Stop" value="18:00"></div></div>
        <div class="field"><label>Active days</label><div class="days-row" data-sch="0">
          <div class="day-chip active" data-bit="1">S</div>
          <div class="day-chip active" data-bit="2">M</div>
          <div class="day-chip active" data-bit="4">T</div>
          <div class="day-chip active" data-bit="8">W</div>
          <div class="day-chip active" data-bit="16">T</div>
          <div class="day-chip active" data-bit="32">F</div>
          <div class="day-chip active" data-bit="64">S</div>
        </div></div>
        <div class="sch-overlap" id="schOverlap0" style="display:none">⚠ Overlaps with another schedule</div>
      </div>

      <div class="card" id="schCard1"><h3>Schedule 2</h3>
        <div class="field"><label><input type="checkbox" id="sch1Enabled" class="sch-cb" data-i="1" style="width:auto;height:auto;transform:scale(1.3);margin-right:8px;vertical-align:middle"> Enable</label></div>
        <div class="field"><label>Start time</label><div class="time-row"><input type="time" id="sch1Start" value="06:00"></div></div>
        <div class="field"><label>Stop time</label><div class="time-row"><input type="time" id="sch1Stop" value="18:00"></div></div>
        <div class="field"><label>Active days</label><div class="days-row" data-sch="1">
          <div class="day-chip active" data-bit="1">S</div>
          <div class="day-chip active" data-bit="2">M</div>
          <div class="day-chip active" data-bit="4">T</div>
          <div class="day-chip active" data-bit="8">W</div>
          <div class="day-chip active" data-bit="16">T</div>
          <div class="day-chip active" data-bit="32">F</div>
          <div class="day-chip active" data-bit="64">S</div>
        </div></div>
        <div class="sch-overlap" id="schOverlap1" style="display:none">⚠ Overlaps with another schedule</div>
      </div>

      <div class="card" id="schCard2"><h3>Schedule 3</h3>
        <div class="field"><label><input type="checkbox" id="sch2Enabled" class="sch-cb" data-i="2" style="width:auto;height:auto;transform:scale(1.3);margin-right:8px;vertical-align:middle"> Enable</label></div>
        <div class="field"><label>Start time</label><div class="time-row"><input type="time" id="sch2Start" value="06:00"></div></div>
        <div class="field"><label>Stop time</label><div class="time-row"><input type="time" id="sch2Stop" value="18:00"></div></div>
        <div class="field"><label>Active days</label><div class="days-row" data-sch="2">
          <div class="day-chip active" data-bit="1">S</div>
          <div class="day-chip active" data-bit="2">M</div>
          <div class="day-chip active" data-bit="4">T</div>
          <div class="day-chip active" data-bit="8">W</div>
          <div class="day-chip active" data-bit="16">T</div>
          <div class="day-chip active" data-bit="32">F</div>
          <div class="day-chip active" data-bit="64">S</div>
        </div></div>
        <div class="sch-overlap" id="schOverlap2" style="display:none">⚠ Overlaps with another schedule</div>
      </div>

    </div></div>
  </div>

  <div class="sec" id="secAdvanced">
    <div class="sec-hdr" onclick="toggleSec('secAdvanced')">
      <div class="sec-left">
        <div class="sec-icon" style="background:#ede9fe;color:#5b21b6"></div>
        <div><div class="sec-title">Advanced Settings</div><div class="sec-sub">Start/stop, auto-restart, recording</div></div>
      </div>
      <svg class="chevron" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="6,9 12,15 18,9"/></svg>
    </div>
    <div class="sec-body"><div class="sec-inner">

      <div class="card"><h3>Starting &amp; Stopping</h3><p class="cardhelp">Start confirmation and min run/off times.</p>
        <div class="field"><label for="startSuccessCurrent">Min run current (A)</label><input type="number" id="startSuccessCurrent" step="0.1" min="0.5" max="5"></div>
        <div class="field"><label for="startVerifyDelay">Start verify delay (s)</label><input type="number" id="startVerifyDelay" min="1" max="10"></div>
        <div class="field"><label for="startFailBlock">Start-fail lockout (s)</label><input type="number" id="startFailBlock" min="1" max="600"></div>
        <div class="field"><label for="minRun">Minimum run (s)</label><input type="number" id="minRun" min="2" max="300"></div>
        <div class="field"><label for="minOff">Minimum off (s)</label><input type="number" id="minOff" min="2" max="600"></div>
      </div>

      <div class="card"><h3>Start again after a stop</h3><p class="cardhelp">If the same stop happens three times quickly, the pump stays off until someone resets it.</p>
        <div class="field"><label for="autoRetryDelay">Restart delay (s)</label><input type="number" id="autoRetryDelay" min="60" max="3600"></div>
        <div class="field"><label for="maxRetries">Max retries</label><input type="number" id="maxRetries" min="1" max="10"></div>
        <div class="check-row"><input type="checkbox" id="tb0"><div><div class="ch-label">Auto restart after overload</div><div class="ch-help">Recommended for brief blockages.</div></div></div>
        <div class="check-row"><input type="checkbox" id="tb1"><div><div class="ch-label">Auto restart after dry run</div><div class="ch-help">Not recommended — keeps running dry.</div></div></div>
        <div class="check-row"><input type="checkbox" id="tb2"><div><div class="ch-label">Auto restart after high voltage</div><div class="ch-help">Usually a mains issue.</div></div></div>
        <div class="check-row"><input type="checkbox" id="tb3"><div><div class="ch-label">Auto restart after low voltage</div><div class="ch-help">Usually a mains issue.</div></div></div>
        <div class="check-row"><input type="checkbox" id="tb4"><div><div class="ch-label">Start again after the meter stops responding</div><div class="ch-help">Safety stops cannot work without readings.</div></div></div>
        <div class="check-row"><input type="checkbox" id="tb5"><div><div class="ch-label">Auto restart after failed start</div><div class="ch-help">Stresses the motor.</div></div></div>
      </div>

      <div class="card"><h3>Recording</h3>
        <div class="field"><label for="logIntervalRunning">Log interval running (s)</label><input type="number" id="logIntervalRunning" min="5" max="60"></div>
        <div class="field"><label for="logIntervalOff">Log interval off (s)</label><input type="number" id="logIntervalOff" min="30" max="600"></div>
        <div class="field"><label for="pzemReadRunning">How often to read the meter (seconds)</label><input type="number" id="pzemReadRunning" min="1" max="5"></div>
      </div>

      <div class="card" style="border-color:#fecaca"><h3 style="color:#991b1b">⚠ Erase or reset</h3>
        <button class="save" id="btnClearData" style="background:linear-gradient(135deg,#ef4444,#dc2626);margin-top:8px;font-size:14px;padding:12px;box-shadow:0 4px 14px rgba(239,68,68,.25)">🗑 Clear History (restarts)</button>
        <button class="save" id="btnDefaults" style="background:linear-gradient(135deg,#6366f1,#4f46e5);margin-top:8px;font-size:14px;padding:12px;box-shadow:0 4px 14px rgba(99,102,241,.25)">Reset to Defaults</button>
      </div>

    </div></div>
  </div>

  <div class="sec" id="secWifi">
    <div class="sec-hdr" onclick="toggleSec('secWifi')">
      <div class="sec-left">
        <div class="sec-icon" style="background:#e0f2fe;color:#075985"></div>
        <div><div class="sec-title">WiFi Network</div><div class="sec-sub">Saved credentials, applied on restart</div></div>
      </div>
      <svg class="chevron" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="6,9 12,15 18,9"/></svg>
    </div>
    <div class="sec-body"><div class="sec-inner">

      <div class="card"><h3>Network credentials</h3>
        <p class="cardhelp">Changes are saved now but only take effect after the device restarts. Tap <b>Restart to apply</b> below — it saves these fields first, then restarts.</p>
        <div class="field"><label for="wifiSsid">Network name</label><p class="help">Your WiFi network name. Leave empty to reset to the built-in default network.</p><input type="text" id="wifiSsid" maxlength="32" autocomplete="off" spellcheck="false" disabled></div>
        <div class="field"><label for="wifiPassword">Password</label><p class="help">Network password. Saved on the device, not sent anywhere else.</p><input type="password" id="wifiPassword" maxlength="64" autocomplete="new-password" disabled></div>
        <button class="save" id="btnReboot" disabled style="background:linear-gradient(135deg,#0891b2,#0e7490);margin-top:12px;font-size:14px;padding:12px;box-shadow:0 4px 14px rgba(8,145,178,.25)">↻ Restart to apply</button>
      </div>

    </div></div>
  </div>

  <button class="save" id="btnSave" style="margin-top:4px">SAVE ALL SETTINGS</button>
  <div class="msg" id="msg"></div>

  <nav class="tab-bar">
    <a href="/"><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 11-11.31 0z"/></svg>Control</a>
    <a href="/dashboard"><svg viewBox="0 0 24 24"><line x1="18" y1="20" x2="18" y2="10"/><line x1="12" y1="20" x2="12" y2="4"/><line x1="6" y1="20" x2="6" y2="14"/></svg>Dashboard</a>
    <a href="/settings" class="active"><svg viewBox="0 0 24 24"><line x1="4" y1="21" x2="4" y2="14"/><line x1="4" y1="10" x2="4" y2="3"/><line x1="12" y1="21" x2="12" y2="12"/><line x1="12" y1="8" x2="12" y2="3"/><line x1="20" y1="21" x2="20" y2="16"/><line x1="20" y1="12" x2="20" y2="3"/><line x1="1" y1="14" x2="7" y2="14"/><line x1="9" y1="8" x2="15" y2="8"/><line x1="17" y1="16" x2="23" y2="16"/></svg>Settings</a>
    <a href="/data"><svg viewBox="0 0 24 24"><path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/><polyline points="14,2 14,8 20,8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>Data</a>
  </nav>
</div>

<div class="offline-toast" id="offlineToast">⚠ offline — retrying…</div>

<script>
const $=id=>document.getElementById(id);
let _offlineEl=null,_offlineT=null;
(function(){_offlineEl=$('offlineToast');const of=window.fetch;window.fetch=function(){const p=of.apply(this,arguments);p.then(()=>{if(_offlineEl)_offlineEl.style.display='none';if(_offlineT){clearTimeout(_offlineT);_offlineT=null}}).catch(()=>{if(_offlineEl){_offlineEl.style.display='block';if(_offlineT)clearTimeout(_offlineT);_offlineT=setTimeout(()=>{if(_offlineEl)_offlineEl.style.display='none'},8000)}});return p}})();
function toggleSec(id){$(id).classList.toggle('open')}
let origWifiSsid='',origWifiPassword='';
async function saveWifi(){const ns=$('wifiSsid').value,np=$('wifiPassword').value;if(ns===origWifiSsid&&np===origWifiPassword)return true;const q=new URLSearchParams();q.append('wifiSsid',ns);q.append('wifiPassword',np);const r=await fetch('/settings/api?'+q.toString(),{method:'POST'});if(r.status!==200)return false;origWifiSsid=ns;origWifiPassword=np;return true}
const fields=['ocRunning','ocStartInstant','ocDelay','dryRunCurrent','dryRunPower','dryRunDelay','dryRunActivation',
  'voltOver','voltUnder','voltWarn','voltCritical','voltageDelay','voltageLockout',
  'startSuccessCurrent','startVerifyDelay','startFailBlock','minRun','minOff','maxRunTime',
  'autoRetryDelay','maxRetries','logIntervalRunning','logIntervalOff','pzemReadRunning'];
function syncMockUI(){$('cMockProfile').disabled=!$('cMock').checked;$('cMockProfile').closest('.field').style.opacity=$('cMock').checked?1:.55;$('mockProfileHint').style.display=$('cMock').checked?'none':'block'}
async function load(){const s=await(await fetch('/settings/api')).json();$('testBanner').style.display=s.mock?'block':'none';$('cMock').checked=s.mock;syncMockUI();fields.forEach(f=>{if($(f))$(f).value=s[f]});origWifiSsid=s.wifiSsid||'';origWifiPassword=s.wifiPassword||'';$('wifiSsid').value=origWifiSsid;$('wifiPassword').value=origWifiPassword;if($('wifiSsid').disabled){$('wifiSsid').disabled=false;$('wifiPassword').disabled=false;$('btnReboot').disabled=false}
  $('tb0').checked=!!(s.tripBehavior&1);$('tb1').checked=!!(s.tripBehavior&2);$('tb2').checked=!!(s.tripBehavior&4);$('tb3').checked=!!(s.tripBehavior&8);$('tb4').checked=!!(s.tripBehavior&16);$('tb5').checked=!!(s.tripBehavior&32);
  for(let i=0;i<3;i++){
    $('sch'+i+'Enabled').checked=!!s['sch'+i+'Enabled'];
    $('sch'+i+'Start').value=String(s['sch'+i+'StartH']||0).padStart(2,'0')+':'+String(s['sch'+i+'StartM']||0).padStart(2,'0');
    $('sch'+i+'Stop').value=String(s['sch'+i+'StopH']||0).padStart(2,'0')+':'+String(s['sch'+i+'StopM']||0).padStart(2,'0');
    const days=s['sch'+i+'Days']||0x7F;
    document.querySelectorAll('.days-row[data-sch="'+i+'"] .day-chip').forEach(c=>{c.classList.toggle('active',!!(days&parseInt(c.dataset.bit)))});
    const ov=$('schOverlap'+i);if(ov)ov.style.display=(s.schOverlap&(1<<i))?'block':'none';
  }
  const hint=$('schTimeHint');
  if(s.timeValid){hint.className='sch-hint';hint.textContent='✓ The controller knows the time'}
  else{hint.className='sch-hint warn';hint.textContent='⏳ The controller does not know the time yet. Times will work once it does.'}
  loadCtMissing();}
function feed(t,cls){const el=$('msg');el.textContent=t;el.className='msg '+(cls||'');clearTimeout(feed._t);feed._t=setTimeout(()=>{if(el.textContent===t){el.textContent='';el.className='msg'}},4000)}
$('btnSave').onclick=async()=>{const bad=fields.filter(f=>{const el=$(f);if(!el||!el.value)return false;const v=parseFloat(el.value),mn=el.min?parseFloat(el.min):-Infinity,mx=el.max?parseFloat(el.max):Infinity;return isNaN(v)||v<mn||v>mx});
  if(bad.length){const names=bad.map(f=>{const lab=$(f)&&$(f).closest('.field')&&$(f).closest('.field').querySelector('label');return lab?lab.textContent.trim():f});feed('Please check: '+names.join(', '),'bad');return}const btn=$('btnSave');btn.disabled=true;btn.textContent='Saving…';const p=new URLSearchParams();
  fields.forEach(f=>{if($(f))p.append(f,$(f).value)});p.append('mock',$('cMock').checked?'1':'0');let tb=0;
  if($('tb0').checked)tb|=1;if($('tb1').checked)tb|=2;if($('tb2').checked)tb|=4;if($('tb3').checked)tb|=8;if($('tb4').checked)tb|=16;if($('tb5').checked)tb|=32;p.append('tripBehavior',tb);
  for(let i=0;i<3;i++){
    p.append('sch'+i+'Enabled',$('sch'+i+'Enabled').checked?'1':'0');
    const st=$('sch'+i+'Start').value.split(':');p.append('sch'+i+'StartH',parseInt(st[0]||0));p.append('sch'+i+'StartM',parseInt(st[1]||0));
    const sp=$('sch'+i+'Stop').value.split(':');p.append('sch'+i+'StopH',parseInt(sp[0]||0));p.append('sch'+i+'StopM',parseInt(sp[1]||0));
    let days=0;document.querySelectorAll('.days-row[data-sch="'+i+'"] .day-chip.active').forEach(c=>days|=parseInt(c.dataset.bit));p.append('sch'+i+'Days',days||0x7F);
  }
  const wc=$('wifiSsid').value!==origWifiSsid||$('wifiPassword').value!==origWifiPassword;
  try{
    const r=await fetch('/settings/api?'+p.toString(),{method:'POST'});if(r.status!==200)throw 1;
    if(!(await saveWifi()))throw 2;
    if($('wifiSsid').value==='')await load();
    feed(wc?'✓ Settings & WiFi saved (restart to apply)':'✓ Settings saved','good');$('testBanner').style.display=$('cMock').checked?'block':'none'
  }
  catch(e){feed(e===2?'⚠ Settings saved, WiFi save failed — retry':'✗ Save failed — unreachable or invalid','bad')}btn.disabled=false;btn.textContent='SAVE ALL SETTINGS'};
$('cMock').addEventListener('change',()=>{syncMockUI();feed($('cMock').checked?'Test readings ON on save':'Test readings OFF on save')});
$('cMockProfile').addEventListener('change',()=>{fetch('/settings/api?mockProfile='+$('cMockProfile').value,{method:'POST'}).then(()=>feed('✓ Profile applied','good'));$('cMock').checked=true;syncMockUI();$('testBanner').style.display='block'});
function loadCtMissing(){fetch('/status').then(r=>r.json()).then(s=>{$('cCtMissing').checked=s.ctMissing===1}).catch(()=>{})}
$('cCtMissing').addEventListener('change',function(){const on=this.checked;
  fetch('/settings/api?ctMissing='+(on?1:0)).then(r=>{if(!r.ok)throw 0;feed(on?'✓ Button-only mode saved':'✓ Normal checks restored','good');loadCtMissing()})
  .catch(()=>{feed('✗ Could not save — try again','bad');loadCtMissing()})});
const bcd=$('btnClearData');bcd.onclick=()=>{if(bcd.dataset.armed==='1'){bcd.dataset.armed='0';bcd.textContent='🗑 Clear History (restarts)';fetch('/settings/clear').then(()=>feed('Erasing…'));return}bcd.dataset.armed='1';bcd.textContent='⚠ TAP AGAIN to confirm';bcd.classList.add('danger-arm');clearTimeout(bcd._t);bcd._t=setTimeout(()=>{bcd.dataset.armed='0';bcd.textContent='🗑 Clear History (restarts)';bcd.classList.remove('danger-arm')},5000)};
const bdf=$('btnDefaults');bdf.onclick=async()=>{if(bdf.dataset.armed!=='1'){bdf.dataset.armed='1';bdf.textContent='⚠ TAP AGAIN to reset';bdf.classList.add('danger-arm');clearTimeout(bdf._t);bdf._t=setTimeout(()=>{bdf.dataset.armed='0';bdf.textContent='↺ Reset to Defaults';bdf.classList.remove('danger-arm')},5000);return}
  bdf.dataset.armed='0';bdf.textContent='↺ Reset to Defaults';bdf.classList.remove('danger-arm');
  try{const r=await fetch('/settings/api?action=defaults',{method:'POST'});if(!r.ok)throw 0;feed('✓ Reset to defaults','good');load()}catch(e){feed('✗ Failed','bad')}};
document.querySelectorAll('.days-row').forEach(row=>{row.querySelectorAll('.day-chip').forEach(c=>c.addEventListener('click',()=>c.classList.toggle('active')))});
const brb=$('btnReboot');brb.onclick=async()=>{if(brb.dataset.armed!=='1'){brb.dataset.armed='1';brb.textContent='⚠ TAP AGAIN to restart';brb.classList.add('danger-arm');clearTimeout(brb._t);brb._t=setTimeout(()=>{brb.dataset.armed='0';brb.textContent='↻ Restart to apply';brb.classList.remove('danger-arm')},5000);return}brb.dataset.armed='0';brb.textContent='↻ Restart to apply';brb.classList.remove('danger-arm');try{if(!(await saveWifi())){feed('✗ WiFi save failed — not restarting','bad');return}feed('↻ Saved — restarting…');await fetch('/reboot')}catch(e){feed('✗ Save failed — not restarting','bad')}};
load();
</script>
</body>
</html>
)rawliteral";

// ============================================
// DATA PAGE (/data)
// ============================================
const char DATA_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>motorESP - Data Log</title>
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Ctext y='.9em' font-size='90'%3E💧%3C/text%3E%3C/svg%3E">
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:ui-sans-serif,system-ui,'Segoe UI Variable','Segoe UI',sans-serif;background:radial-gradient(800px 360px at 8% -8%,rgba(15,118,110,.13),transparent 62%),radial-gradient(680px 360px at 105% 4%,rgba(14,116,144,.11),transparent 60%),#eef3f5;color:#10202c;min-height:100dvh}
.container{max-width:820px;margin:0 auto;padding:16px;padding-bottom:70px}
.hdr{display:flex;align-items:center;gap:10px;padding:14px 0;margin-bottom:12px}
.hdr-logo{width:40px;height:40px;background:linear-gradient(135deg,#3b82f6,#06b6d4);border-radius:12px;display:flex;align-items:center;justify-content:center;font-size:20px;box-shadow:0 2px 8px rgba(59,130,246,.3)}
.hdr h1{font-size:17px;font-weight:700;color:#0f172a}
.card{background:#fff;border:1px solid #e2e8f0;border-radius:14px;padding:16px;margin-bottom:12px;box-shadow:0 1px 3px rgba(0,0,0,.04)}
.card h3{margin:0 0 4px;font-size:14px;color:#334155;font-weight:700}
.card .cardhelp{font-size:12px;color:#64748b;margin:0 0 10px;line-height:1.5}
table{width:100%;border-collapse:collapse;font-size:12px}
th,td{padding:7px 6px;border-bottom:1px solid #f1f5f9;text-align:center}
th{background:#f8fafc;color:#64748b;text-transform:uppercase;font-size:10px;font-weight:600}
.load-more{width:100%;padding:13px;border:2px solid #e2e8f0;background:#fff;border-radius:12px;font-weight:700;cursor:pointer;font-size:14px;color:#334155;transition:all .15s}
.load-more:active{background:#f1f5f9;transform:scale(.98)}
.summary{font-size:12px;color:#475569;margin-bottom:8px}
.msg{font-size:13px;font-weight:700;text-align:center;border-radius:8px;padding:10px;margin-top:10px}
.msg.good{color:#166534;background:#f0fdf4;border:1px solid #86efac}
.msg.bad{color:#991b1b;background:#fef2f2;border:1px solid #fca5a5}
.bits{font-size:10px;font-weight:700}
.bits .chip{display:inline-block;padding:2px 6px;border-radius:8px;margin:1px;white-space:nowrap}
.chip-run{background:#dcfce7;color:#166534}
.chip-fault{background:#fee2e2;color:#991b1b}
.chip-auto{background:#dbeafe;color:#1e40af}
.chip-off{background:#f1f5f9;color:#475569}
.chip-start{background:#dbeafe;color:#1e40af}
.chip-stop{background:#fef3c7;color:#92400e}
.info-tip{position:relative;display:inline-block;margin-left:4px;cursor:help;-webkit-user-select:none;user-select:none;-webkit-touch-callout:none;touch-action:manipulation}
.info-tip .tip{display:none;position:absolute;bottom:calc(100% + 6px);left:50%;transform:translateX(-50%);background:#1e293b;color:#f1f5f9;font-size:10px;line-height:1.5;font-weight:400;padding:8px 10px;border-radius:8px;white-space:normal;text-align:left;width:max-content;max-width:min(260px,78vw);z-index:20}
.info-tip:hover .tip{display:block}
.info-tip.tap .tip{display:block}
.info-tip .tip::after{content:'';position:absolute;top:100%;left:50%;transform:translateX(-50%);border:5px solid transparent;border-top-color:#1e293b}
@media(max-width:600px){.info-tip .tip{position:fixed;left:50%;transform:translateX(-50%);bottom:auto;top:14vh;max-width:86vw}.info-tip .tip::after{display:none}}
.tab-bar{position:fixed;bottom:0;left:0;right:0;background:#fff;display:flex;border-top:1px solid #e2e8f0;z-index:10;box-shadow:0 -2px 10px rgba(0,0,0,.04);padding-bottom:env(safe-area-inset-bottom,0)}
.tab-bar a{flex:1;display:flex;flex-direction:column;align-items:center;padding:10px 0 8px;text-decoration:none;color:#94a3b8;font-size:10px;font-weight:600;gap:3px;position:relative;transition:color .15s}
.tab-bar a.active{color:#0f766e}
.tab-bar a.active::before{content:'';position:absolute;top:0;left:25%;right:25%;height:2px;background:#0f766e;border-radius:0 0 2px 2px}
.tab-bar a:active{opacity:.7}
.tab-bar svg{width:20px;height:20px;stroke-width:2;stroke:currentColor;fill:none;flex-shrink:0}
.banner-test{background:#fff7ed;border:1px solid #fed7aa;color:#9a3412;border-radius:10px;padding:9px 12px;font-weight:700;font-size:12px;margin-bottom:12px;text-align:center}
.offline-toast{position:fixed;top:56px;left:50%;transform:translateX(-50%);background:#9a3412;color:#fff;padding:6px 14px;border-radius:10px;font-size:11px;font-weight:700;z-index:99;display:none;max-width:calc(100vw - 24px);box-shadow:0 8px 20px -8px rgba(154,52,18,.85)}
</style>
</head>
<body>
<div class="container">
  <div class="hdr"><div class="hdr-logo">📋</div><h1>Pump History</h1></div>
  <div id="testBanner" class="banner-test" style="display:none">Test readings are ON</div>

  <div class="card">
    <div class="summary" id="summary">Loading…</div>
    <div style="overflow-x:auto">
    <table>
      <thead><tr><th>Session</th><th>Run time (sec)</th><th>Volts</th><th>Current draw</th><th>Electricity used</th><th>Power quality</th><th>Status</th></tr></thead>
      <tbody id="rows"></tbody>
    </table>
    </div>
    <div style="height:10px"></div>
    <button class="load-more" id="loadMore">LOAD MORE</button>
    <div id="loadErr" class="msg bad" style="display:none"></div>
    <div id="loadOk" class="msg good" style="display:none"></div>
  </div>

  <nav class="tab-bar">
    <a href="/"><svg viewBox="0 0 24 24"><path d="M12 2.69l5.66 5.66a8 8 0 11-11.31 0z"/></svg>Control</a>
    <a href="/dashboard"><svg viewBox="0 0 24 24"><line x1="18" y1="20" x2="18" y2="10"/><line x1="12" y1="20" x2="12" y2="4"/><line x1="6" y1="20" x2="6" y2="14"/></svg>Dashboard</a>
    <a href="/settings"><svg viewBox="0 0 24 24"><line x1="4" y1="21" x2="4" y2="3"/><line x1="12" y1="21" x2="12" y2="3"/><line x1="20" y1="21" x2="20" y2="3"/><line x1="1" y1="14" x2="7" y2="14"/><line x1="17" y1="16" x2="23" y2="16"/></svg>Settings</a>
    <a href="/data" class="active"><svg viewBox="0 0 24 24"><path d="M14 2H6a2 2 0 00-2 2v16a2 2 0 002 2h12a2 2 0 002-2V8z"/><polyline points="14,2 14,8 20,8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/></svg>Data</a>
  </nav>
</div>

<div class="offline-toast" id="offlineToast">⚠ offline — retrying…</div>

<script>
const $=id=>document.getElementById(id);
let _offlineEl=null,_offlineT=null;
(function(){_offlineEl=$('offlineToast');const of=window.fetch;window.fetch=function(){const p=of.apply(this,arguments);p.then(()=>{if(_offlineEl)_offlineEl.style.display='none';if(_offlineT){clearTimeout(_offlineT);_offlineT=null}}).catch(()=>{if(_offlineEl){_offlineEl.style.display='block';if(_offlineT)clearTimeout(_offlineT);_offlineT=setTimeout(()=>{if(_offlineEl)_offlineEl.style.display='none'},8000)}});return p}})();
let sinceBoot=0,sinceTime=0;
function hexToBytes(h){const a=[];for(let i=0;i<h.length;i+=2)a.push(parseInt(h.substr(i,2),16));return a}
const CODE_LBL=['Off','Starting from the app','Starting on schedule','Starting from the wall switch','Restarting after a stop (app)','Restarting after a stop (schedule)','Restarting after a stop (wall switch)','Running from the app','Running on schedule','Running from the wall switch','Restarted after a stop (app)','Restarted after a stop (schedule)','Restarted after a stop (wall switch)','Running on app and schedule','Running on wall switch and schedule','Restarted after a stop (app and schedule)','Restarted after a stop (wall switch and schedule)','Stopping from the app','Stopping on schedule','Stopping — run time finished','Stopped — overload','Stopped — no water','Stopped — voltage too high','Stopped — voltage too low','Stopped — meter not responding','Stopped — motor did not start','Control is off'];
const CODE_CLS=['chip-off','chip-start','chip-start','chip-start','chip-start','chip-start','chip-start','chip-run','chip-run','chip-run','chip-run','chip-run','chip-run','chip-run','chip-run','chip-run','chip-run','chip-stop','chip-stop','chip-stop','chip-fault','chip-fault','chip-fault','chip-fault','chip-fault','chip-fault','chip-off'];
const CAUSES_STARTFAIL='Possible causes: a faulty switch, a blown fuse, a stuck motor, or a broken wire';
const CODE_TIP=['','Starting — the app asked the pump to start.','Starting — the set start time was reached.','Starting — the wall switch started the pump.','Starting again after a safety stop that came from the app.','Starting again after a safety stop that came from the schedule.','Starting again after a safety stop that came from the wall switch.','Running — started from the app.','Running — the schedule is on.','Running — started by the wall switch.','Running again after a safety stop that came from the app.','Running again after a safety stop that came from the schedule.','Running again after a safety stop that came from the wall switch.','Running because the schedule and the app both asked for it.','Running because the schedule and the wall switch both asked for it.','Running again after a safety stop, from the app and schedule.','Running again after a safety stop, from the wall switch and schedule.','Stopping — the app asked the pump to stop.','Stopping — the set stop time was reached.','Stopping — the pump has run long enough.','Stopped — the pump drew too much power.','Stopped — no water was detected.','Stopped — the voltage was too high.','Stopped — the voltage was too low.','Stopped — the meter stopped responding.',CAUSES_STARTFAIL,'Pump control is off. Readings are still shown.'];
function chips(st){
  const cls=CODE_CLS[st]||'chip-off',lbl=CODE_LBL[st]||('CODE '+st);
  let tip='';
  if(st===25)tip='<span class="info-tip">ⓘ<span class="tip">'+CAUSES_STARTFAIL+'</span></span>';
  return'<span class="bits"><span class="chip '+cls+'">'+lbl+tip+'</span></span>'
}
async function loadMore(){const btn=$('loadMore'),errEl=$('loadErr');btn.disabled=true;btn.textContent='Loading…';if(errEl)errEl.style.display='none';let url='/data/api?count=100&dir=back';if(sinceBoot||sinceTime)url+='&boot='+sinceBoot+'&time='+sinceTime;let d;try{d=await(await fetch(url)).json()}catch(e){btn.disabled=false;btn.textContent='LOAD MORE';if(errEl){errEl.style.display='block';errEl.textContent='Could not load — check connection.'}return}
  btn.disabled=false;btn.textContent='LOAD MORE';if(sinceBoot===0&&sinceTime===0)$('rows').innerHTML='';const rows=hexToBytes(d.logs),tbody=$('rows');let added=0;
  for(let i=0;i+11<=rows.length;i+=11){const b=rows.slice(i,i+11),timeSec=b[0]|(b[1]<<8)|(b[2]<<16)|(b[3]<<24),volt=200+b[4],cur=((b[5]|(b[6]<<8))/10).toFixed(1),pf=b[8]>=254?'-':(b[8]/100).toFixed(2),st=b[9],boot=b[10];
    const tr=document.createElement('tr');tr.innerHTML='<td>'+boot+'</td><td>'+timeSec+'</td><td>'+volt+'</td><td>'+cur+'</td><td>'+(b[7]/1000).toFixed(2)+'</td><td>'+pf+'</td><td>'+chips(st)+'</td>';tbody.appendChild(tr);sinceBoot=boot;sinceTime=timeSec;added++}
  const okEl=$('loadOk');if(okEl){okEl.style.display='block';okEl.textContent=added>0?'✓ Loaded '+added+' row'+(added>1?'s':''):'✓ Up to date';clearTimeout(loadMore._okT);loadMore._okT=setTimeout(()=>{okEl.style.display='none'},4000)}
  if(added===0&&d.totalLogs===0){$('summary').textContent='No entries yet.'}
  else{const shown=tbody.children.length,total=d.totalLogs;if(shown>=total||added===0){$('summary').textContent=total+' total · all '+shown+' shown';btn.disabled=true;btn.textContent='✓ All loaded'}
  else{const pct=total?Math.round(shown/total*100):0;btn.disabled=false;btn.textContent='LOAD MORE ('+shown+'/'+total+' · ~'+pct+'%)';$('summary').textContent=total+' total · '+shown+' shown (newest first)'}}
  _applyTip();
}
$('loadMore').onclick=loadMore;loadMore();
fetch('/status').then(r=>r.json()).then(s=>{$('testBanner').style.display=s.mock?'block':'none'});
var _openTip=-1;function _applyTip(){var ts=document.querySelectorAll('.info-tip');for(var i=0;i<ts.length;i++)ts[i].classList.toggle('tap',i===_openTip)}
document.addEventListener('touchstart',function(e){var t=e.target.closest?e.target.closest('.info-tip'):null;if(t){e.preventDefault();var ts=document.querySelectorAll('.info-tip');for(var i=0;i<ts.length;i++){if(ts[i]===t){_openTip=(_openTip===i)?-1:i;break}}_applyTip()}else{_openTip=-1;_applyTip()}},{passive:false});
document.addEventListener('click',function(e){if(!(e.target.closest&&e.target.closest('.info-tip'))){_openTip=-1;_applyTip()}});
</script>
</body>
</html>
)rawliteral";

#endif
