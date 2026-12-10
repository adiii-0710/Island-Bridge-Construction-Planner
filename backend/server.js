import http from 'node:http';
import {spawn} from 'node:child_process';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const here=path.dirname(fileURLToPath(import.meta.url));
const bin=path.resolve(here,'../build/island_bridge');
const allowedOrigin='http://127.0.0.1:5173';
function send(res,status,data){res.writeHead(status,{'Content-Type':'application/json','Access-Control-Allow-Origin':allowedOrigin,'Access-Control-Allow-Methods':'POST, OPTIONS','Access-Control-Allow-Headers':'Content-Type'});res.end(JSON.stringify(data));}
function parseResults(output){
  const islands=Number(output.match(/^Islands: (\d+)/m)?.[1]??0);
  const heading=/^(Repeated BFS|Multi-source BFS): (minimum bridge length = (\d+) water cell\(s\)|no bridge applicable[^\n]*)$/gm;
  return [...output.matchAll(heading)].map(m=>{
    const start=m.index+m[0].length,end=output.indexOf('\nGrid:',start),block=output.slice(start,end<0?undefined:end);
    const coords=block.match(/Bridge coordinates \(row,column\): ([^\n]*)/)?.[1]??'';
    const path=[...coords.matchAll(/\((\d+),(\d+)\)/g)].map(c=>({row:Number(c[1]),column:Number(c[2])}));
    const counts=block.match(/Explored cells: (\d+), queue pushes: (\d+), neighbor checks: (\d+), candidate collisions: (\d+)/);
    const timing=block.match(/Runtime: ([\d.]+) ms; estimated auxiliary memory: (\d+) bytes/);
    return {algorithm:m[1],islands,applicable:m[3]!==undefined,bridge_length:m[3]===undefined?null:Number(m[3]),path,explored_cells:Number(counts?.[1]??0),queue_pushes:Number(counts?.[2]??0),neighbor_checks:Number(counts?.[3]??0),candidate_collisions:Number(counts?.[4]??0),runtime_ms:Number(timing?.[1]??0),estimated_auxiliary_bytes:Number(timing?.[2]??0)};
  });
}
const server=http.createServer((req,res)=>{
  if(req.method==='OPTIONS'){res.writeHead(204,{'Access-Control-Allow-Origin':allowedOrigin,'Access-Control-Allow-Methods':'POST, OPTIONS','Access-Control-Allow-Headers':'Content-Type'});res.end();return;}
  if(req.method!=='POST'||req.url!=='/api/solve'){send(res,404,{error:'Not found'});return;}
  let body='';req.on('data',chunk=>{body+=chunk;if(body.length>1024*1024){send(res,413,{error:'Request body exceeds 1 MB'});req.destroy();}});
  req.on('end',()=>{
    let data;try{data=JSON.parse(body);}catch{return send(res,400,{error:'Body must be valid JSON'});}
    const {grid,algorithm='multi'}=data??{};
    if(!Array.isArray(grid)||!grid.length||!Array.isArray(grid[0])||!grid[0].length||grid.some(row=>!Array.isArray(row)||row.length!==grid[0].length||row.some(x=>x!==0&&x!==1)))return send(res,400,{error:'grid must be a nonempty rectangular array of 0 and 1'});
    const cmd={baseline:'baseline',multi:'multi',compare:'compare'}[algorithm];if(!cmd)return send(res,400,{error:'algorithm must be baseline, multi, or compare'});
    const input=`${grid.length} ${grid[0].length}\n${grid.map(row=>row.join(' ')).join('\n')}\n`;
    const child=spawn(bin,[cmd],{stdio:['pipe','pipe','pipe']});let stdout='',stderr='',sent=false;
    child.on('error',()=>{sent=true;send(res,500,{error:'C++ executable unavailable; run make first'});});
    child.stdout.on('data',chunk=>stdout+=chunk);child.stderr.on('data',chunk=>stderr+=chunk);
    child.on('close',code=>{if(sent)return;if(code!==0)return send(res,400,{error:stderr||'solver failed'});send(res,200,{output:stdout,results:parseResults(stdout)});});
    child.stdin.end(input);
  });
});
server.listen(3001,'127.0.0.1',()=>console.log('Backend listening on http://127.0.0.1:3001'));
