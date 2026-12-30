const PW='admin123',MIN=1,MAX=100,MAXC=100,KEY='smartvote.cr.v2';
const $=s=>document.querySelector(s);
const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const fresh=()=>({phase:'login',d:{c:300,v:600},end:0,tot:1,cands:[],voters:[],ballots:[]});
function load(){try{const r=localStorage.getItem(KEY);if(r)return JSON.parse(r)}catch(e){}return fresh()}
let S=load(),V={id:null,name:'',sel:null};
let adminIn=false,page=S.phase==='vote'?'student':'admin';
function showPage(p){page=p;adminIn=false;V={id:null,name:'',sel:null};render()}
function adminLogin(){if($('#apw').value!==PW)return toast('Incorrect admin password.',1);adminIn=true;render()}
function removeStudent(id){if(hasVoted(id))return toast('This student has already voted.',1);S.voters=S.voters.filter(v=>v.id!==id);save();render()}
function adminPage(){return `<div class="card"><h1>Admin login</h1><p class="sub">For the class teacher or election officer.</p>
<div class="row"><div><label>Admin password</label><input id="apw" type="password" autocomplete="off" onkeydown="if(event.key==='Enter')adminLogin()"></div></div>
<div class="actions"><button onclick="adminLogin()">Log in</button></div></div>`}
function studentPage(){
if(S.phase!=='vote')return `<div class="card empty">${S.phase==='results'?'Voting has closed.':'Voting has not started yet.'}</div>`;
if(!V.id)return timer()+`<div class="card"><h1>Student login</h1><p class="sub">Your password is your official college roll number.</p>
<div class="row"><div><label>Class roll number</label><input id="vid" inputmode="numeric"></div><div><label>Password (college roll no.)</label><input id="vpw" type="password" autocomplete="off" onkeydown="if(event.key==='Enter')studentLogin()"></div></div>
<div class="actions"><button onclick="studentLogin()">Log in</button></div></div>`;
return timer()+`<div class="card"><h2>Welcome, ${esc(V.name)}</h2><p class="sub">Choose your Class Representative. You can only vote once.</p><div class="list">${S.cands.map(c=>`<button class="item cand ${V.sel===c.id?'sel':''}" onclick="V.sel=${c.id};render()"><span class="num">#${c.id}</span><span><b>${esc(c.name)}</b><br><small>${esc(c.party)}</small></span></button>`).join('')}</div>
<div class="actions" style="margin-top:14px"><button ${V.sel?'':'disabled'} onclick="cast()">Submit vote</button><button class="ghost" onclick="showPage('student')">Log out</button></div></div>`}
function save(){try{localStorage.setItem(KEY,JSON.stringify(S))}catch(e){}}
function toast(m,bad){const t=$('#toast');t.textContent=m;t.className='toast show'+(bad?' bad':'');clearTimeout(toast.h);toast.h=setTimeout(()=>t.className='toast',2600)}
function askPw(title){return new Promise(res=>{const d=$('#dlg'),i=$('#dpw');$('#dt').textContent=title;i.value='';$('#derr').textContent='';d.showModal();i.focus();
$('#dform').onsubmit=e=>{e.preventDefault();if(i.value===PW){d.close();res(true)}else{$('#derr').textContent='Incorrect password.';i.select()}};
$('#dcancel').onclick=()=>{d.close();res(false)}})}
const fmt=s=>String(Math.floor(s/60)).padStart(2,'0')+':'+String(s%60).padStart(2,'0');
function go(p,secs){S.phase=p;if(secs){S.end=Date.now()+secs*1000;S.tot=secs}save();V={id:null,name:'',sel:null};render()}
function next(){const p=S.phase;if(p==='cand')go('voter',S.d.v);else if(p==='voter')go('vsetup');else if(p==='vote')go('results')}
function tick(){if(!['cand','voter','vote'].includes(S.phase))return;const left=Math.max(0,Math.ceil((S.end-Date.now())/1000));
const t=$('#t');if(t){t.textContent=fmt(left);$('#tb').style.width=(left/S.tot*100)+'%'}
if(left<=0){toast('Time expired for this phase.');next()}}
setInterval(tick,500);

const timer=()=>`<div class="card timer"><div><small>Time left</small><b id="t">--:--</b></div><div class="bar"><i id="tb"></i></div></div>`;
const hasVoted=id=>S.ballots.some(b=>b.v===id);
const clean=s=>s.replace(/\|/g,' ').replace(/\s+/g,' ').trim();
const candItem=c=>`<div class="item"><span class="num">#${c.id}</span><div><b>${esc(c.name)}</b><br><small>${esc(c.party)}</small></div></div>`;

const views={
login(){return `<div class="card"><h1>Set up the CR election</h1><p class="sub">Choose how long each registration phase lasts.</p>
<div class="row"><div><label>Candidate registration (seconds)</label><input id="dc" type="number" min="1" value="${S.d.c}"></div>
<div><label>Student registration (seconds)</label><input id="dv" type="number" min="1" value="${S.d.v}"></div></div>
<div class="actions"><button onclick="startElection()">Start election</button></div></div>`},
cand(){return timer()+`<div class="card"><h2>Register a candidate</h2><div class="row"><div><label>Candidate name</label><input id="cn" maxlength="60"></div><div><label>Manifesto (one line)</label><input id="cp" maxlength="100" onkeydown="if(event.key==='Enter')addCand()"></div></div>
<div class="actions"><button class="ghost" onclick="goBack('login')">← Back</button><button onclick="addCand()">Add candidate</button><button class="ghost" onclick="endPhase('Close candidate registration')">End registration</button></div></div>
<div class="card"><h2>Candidates (${S.cands.length})</h2><div class="list">${S.cands.map(candItem).join('')||'<div class="empty">No candidates registered yet.</div>'}</div></div>`},
voter(){return timer()+`<div class="card"><h2>Register a student</h2><p class="sub">Class roll numbers ${MIN} to ${MAX}. The college roll number is the student's password.</p><div class="row"><div><label>Class roll number</label><input id="vi" inputmode="numeric"></div><div><label>Student name</label><input id="vn" maxlength="60"></div><div><label>College roll no.</label><input id="vc" maxlength="30" onkeydown="if(event.key==='Enter')addVoter()"></div></div>
<div class="actions"><button class="ghost" onclick="goBack('cand')">← Back</button><button onclick="addVoter()">Register student</button><button class="ghost" onclick="endPhase('Close student registration')">End registration</button></div></div>
<div class="card"><h2>Registered students (${S.voters.length})</h2><div class="list">${S.voters.map(v=>`<div class="item"><span class="num">${v.id}</span><b style="flex:1">${esc(v.name)}</b><button class="ghost" onclick="removeStudent('${v.id}')">Remove</button></div>`).join('')||'<div class="empty">No students registered yet.</div>'}</div></div>`},
vsetup(){return `<div class="card"><h1>Open the voting phase</h1><p class="sub">${S.cands.length} candidate(s) and ${S.voters.length} registered student(s).</p>
${S.cands.length?`<div class="row"><div><label>Voting duration (seconds)</label><input id="dz" type="number" min="1" value="600"></div></div><div class="actions"><button class="ghost" onclick="goBack('voter')">← Back</button><button onclick="startVoting()">Start voting</button></div>`
:`<p>No candidates are available, so voting is skipped.</p><div class="actions"><button class="ghost" onclick="goBack('voter')">← Back</button><button onclick="go('results')">Go to results</button></div>`}</div>`},
vote(){return timer()+`<div class="stats"><div class="stat"><b>${S.ballots.length}</b><small>votes cast</small></div><div class="stat"><b>${S.voters.length}</b><small>registered students</small></div></div>
<div class="card"><h2>Voting is open</h2><p class="sub">Students vote from the Student login tab. Opening it logs you out.</p><div class="actions"><button onclick="showPage('student')">Go to student login</button><button class="ghost" onclick="endPhase('End voting')">End voting</button></div></div>`},
results(){const counts=S.cands.map(c=>({...c,n:S.ballots.filter(b=>b.c===c.id).length}));const total=S.ballots.length,max=Math.max(0,...counts.map(c=>c.n));
const winners=counts.filter(c=>c.n===max);let ban='';
if(!S.cands.length)ban='<div class="card empty">No candidates were registered.</div>';
else if(!max)ban='<div class="card empty">No votes were cast.</div>';
else ban=`<div class="banner">${winners.length>1?`Tie between <b>${winners.map(w=>esc(w.name)).join(', ')}</b> with ${max} votes each`:`Winner: <b>${esc(winners[0].name)}</b> with ${max} vote${max===1?'':'s'}`}</div>`;
const turn=S.voters.length?Math.round(total/S.voters.length*100):0;
return `<div class="card"><h1>Election results</h1><p class="sub">Final tally from the ballot box.</p>${ban}
<div class="stats" style="margin-top:14px"><div class="stat"><b>${total}</b><small>total votes</small></div><div class="stat"><b>${S.voters.length}</b><small>registered voters</small></div><div class="stat"><b>${turn}%</b><small>turnout</small></div></div>
${counts.map(c=>`<div class="res ${max&&c.n===max?'win':''}"><div class="top"><span>${esc(c.name)} <small>${esc(c.party)}</small></span><span>${c.n}</span></div><div class="track"><i style="width:${max?c.n/max*100:0}%"></i></div></div>`).join('')}
<div class="actions" style="margin-top:18px"><button class="ghost" onclick="goBack('vsetup')">← Reopen voting</button><button class="warn" onclick="resetAll()">Start a new election</button></div></div>`}
};

function render(){const order=[['login','Setup'],['cand','Candidates'],['voter','Students'],['vote','Voting'],['results','Results']];
const idx={login:0,cand:1,voter:2,vsetup:3,vote:3,results:4}[S.phase],admin=page==='admin'&&adminIn;
$('#tabs').innerHTML=[['admin','Admin login'],['student','Student login']].map(([p,t])=>`<button class="${page===p?'':'ghost'}" onclick="showPage('${p}')">${t}</button>`).join('');
$('#steps').innerHTML=admin?order.map((o,i)=>`<li class="${i===idx?'on':i<idx?'done':''}" ${i<idx?`onclick="goBack('${o[0]==='vote'?'vsetup':o[0]}')" style="cursor:pointer"`:''}>${i<idx?'✓ ':''}${o[1]}</li>`).join(''):'';
$('#app').innerHTML=page==='student'?studentPage():adminIn?views[S.phase]():adminPage();tick();const f=$('#app input');if(f)f.focus()}
async function startElection(){const c=parseInt($('#dc').value),v=parseInt($('#dv').value);
if(!(c>0&&v>0))return toast('Enter positive whole numbers.',1);
S.d={c,v};go('cand',c)}
function addCand(){const n=clean($('#cn').value),p=clean($('#cp').value);
if(!n||!p)return toast('Name and manifesto are required.',1);
if(S.cands.some(c=>c.name.toLowerCase()===n.toLowerCase()))return toast('This candidate is already added.',1);
if(S.cands.length>=MAXC)return toast('Candidate limit reached.',1);
const id=S.cands.reduce((m,c)=>Math.max(m,c.id),0)+1;S.cands.push({id,name:n,party:p});save();render();toast(`Candidate added with ID ${id}.`)}
function addVoter(){const id=$('#vi').value.trim(),n=clean($('#vn').value),pw=$('#vc').value.trim().toUpperCase();
if(!/^\d+$/.test(id)||!n||!pw)return toast('Enter class roll number, name and college roll no.',1);
if(+id<MIN||+id>MAX)return toast(`Class roll number must be between ${MIN} and ${MAX}.`,1);
if(S.voters.some(v=>+v.id===+id))return toast('This class roll number is already registered.',1);
if(S.voters.some(v=>v.pw===pw))return toast('This college roll no. is already registered.',1);
S.voters.push({id:String(+id),name:n,pw});save();render();toast('Student registered.')}
async function goBack(t){if(!(await askPw('Admin password to go back')))return;
if(t==='cand')go('cand',S.d.c);else if(t==='voter')go('voter',S.d.v);else go(t)}
async function endPhase(t){if(await askPw(t))next()}
async function startVoting(){const d=parseInt($('#dz').value);
if(!(d>0))return toast('Enter a positive duration.',1);go('vote',d)}
function studentLogin(){const id=String(+$('#vid').value.trim()),pw=$('#vpw').value.trim().toUpperCase();
const v=S.voters.find(x=>x.id===id&&x.pw===pw);
if(!v)return toast('Wrong roll number or password.',1);
if(hasVoted(id))return toast('You have already voted.',1);
V={id,name:v.name,sel:null};render()}
function cast(){if(S.phase!=='vote'||!V.id||!V.sel||hasVoted(V.id))return toast('Could not record vote.',1);
S.ballots.push({v:V.id,c:V.sel});save();V={id:null,name:'',sel:null};render();toast('Vote recorded. You are logged out.')}
async function resetAll(){if(await askPw('Start a new election (erases all data)')){S=fresh();save();render()}}
render();