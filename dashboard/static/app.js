const $ = (id) => document.getElementById(id);
async function getJSON(url, options={}) { const r = await fetch(url, options); return r.json(); }
function fmtTime(iso){ try{return new Date(iso).toISOString().replace('T',' ').replace('.000Z','Z')}catch{return iso} }
function eventClass(type){ return ['ACCESS_DENIED','ALARM'].includes(type) ? 'bad' : ['ACCESS_GRANTED','UNLOCKED','LOCKED','BOOT','LOCKOUT_END'].includes(type) ? 'ok' : ''; }
async function refresh(){
  const s = await getJSON('/api/status');
  $('lockState').textContent = s.locked ? 'LOCKED' : 'UNLOCKED';
  $('alarmState').textContent = s.alarm ? 'ACTIVE' : 'NORMAL';
  $('attempts').textContent = `${s.failed_attempts} / 3`;
  $('source').textContent = s.source;
  $('lastEvent').textContent = s.last_event;
  $('door').classList.toggle('open', !s.locked);
  const pill=$('statusPill'); pill.textContent=s.alarm?'ALARM ACTIVE':(s.locked?'SECURED':'ACCESS OPEN'); pill.className='pill'+(s.alarm?' danger':'');
  const events=await getJSON('/api/events');
  $('eventRows').innerHTML = events.length ? events.map(e=>`<tr><td>${fmtTime(e.time)}</td><td class="tag ${eventClass(e.type)}">${e.type}</td><td>${e.message}</td><td>${e.source}</td></tr>`).join('') : '<tr><td colspan="4">No events yet. Use the demo controls.</td></tr>';
}
document.querySelectorAll('button[data-action]').forEach(btn=>btn.addEventListener('click', async()=>{await getJSON('/api/simulate/'+btn.dataset.action,{method:'POST'});refresh();}));
refresh(); setInterval(refresh, 1000);
