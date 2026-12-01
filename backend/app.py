from flask import Flask, request, jsonify, send_from_directory
from flask_cors import CORS
import subprocess, os, shutil

ROOT = os.path.dirname(os.path.abspath(__file__))
PROJECT = os.path.dirname(ROOT)
FRONTEND = os.path.join(PROJECT, 'frontend')
SOURCE = os.path.join(PROJECT, 'c_engine', 'traffic_engine.c')
EXE = os.path.join(PROJECT, 'c_engine', 'traffic_engine.exe' if os.name == 'nt' else 'traffic_engine')
app = Flask(__name__, static_folder=FRONTEND)
CORS(app)

# Road list uses the same edge order as the C graph.
roads = [
 {'from':0,'to':1,'distance':2.0,'traffic':2}, {'from':0,'to':2,'distance':1.5,'traffic':3},
 {'from':0,'to':3,'distance':3.0,'traffic':1}, {'from':0,'to':4,'distance':3.8,'traffic':2}, {'from':0,'to':6,'distance':3.2,'traffic':2},
 {'from':1,'to':0,'distance':2.0,'traffic':2}, {'from':1,'to':2,'distance':1.8,'traffic':1}, {'from':1,'to':7,'distance':4.2,'traffic':1},
 {'from':2,'to':0,'distance':1.5,'traffic':3}, {'from':2,'to':1,'distance':1.8,'traffic':1}, {'from':2,'to':4,'distance':2.5,'traffic':2},
 {'from':3,'to':0,'distance':3.0,'traffic':1}, {'from':3,'to':4,'distance':3.5,'traffic':1}, {'from':3,'to':5,'distance':8.0,'traffic':2},
 {'from':4,'to':0,'distance':3.8,'traffic':2}, {'from':4,'to':2,'distance':2.5,'traffic':2}, {'from':4,'to':3,'distance':3.5,'traffic':1},
 {'from':5,'to':3,'distance':8.0,'traffic':2}, {'from':5,'to':6,'distance':4.0,'traffic':2},
 {'from':6,'to':0,'distance':3.2,'traffic':2}, {'from':6,'to':5,'distance':6.0,'traffic':2}
]
locations = [
 {'id':0,'name':'Silk Board','lat':12.9177,'lon':77.6233}, {'id':1,'name':'BTM Layout','lat':12.9166,'lon':77.6101},
 {'id':2,'name':'Madiwala','lat':12.9216,'lon':77.6174}, {'id':3,'name':'HSR Layout','lat':12.9116,'lon':77.6389},
 {'id':4,'name':'Koramangala','lat':12.9352,'lon':77.6245}, {'id':5,'name':'Electronic City','lat':12.8452,'lon':77.6602},
 {'id':6,'name':'Bommanahalli','lat':12.8996,'lon':77.6170}, {'id':7,'name':'JP Nagar','lat':12.9063,'lon':77.5857}
]

def compile_engine():
    if os.path.exists(EXE) and os.path.getmtime(EXE) >= os.path.getmtime(SOURCE): return True
    compiler = shutil.which('gcc') or shutil.which('clang')
    if not compiler: return False
    cmd = [compiler, SOURCE, '-O2', '-o', EXE]
    try: subprocess.run(cmd, check=True, capture_output=True, text=True); return True
    except Exception: return False

@app.get('/')
def home(): return send_from_directory(FRONTEND, 'index.html')
@app.get('/<path:path>')
def static_files(path): return send_from_directory(FRONTEND, path)
@app.get('/api/locations')
def get_locations(): return jsonify(locations)
@app.get('/api/roads')
def get_roads(): return jsonify(roads)
@app.post('/api/traffic')
def update_traffic():
    data=request.get_json(force=True); idx=int(data.get('road_index',-1)); level=int(data.get('traffic',-1))
    if idx<0 or idx>=len(roads) or level not in range(4): return jsonify({'error':'Invalid road or traffic level'}),400
    roads[idx]['traffic']=level
    return jsonify({'message':'Traffic condition updated','road':roads[idx]})
@app.post('/api/route')
def find_route():
    data=request.get_json(force=True); start=int(data.get('start',0)); end=int(data.get('end',5))
    if start not in range(len(locations)) or end not in range(len(locations)): return jsonify({'error':'Select valid locations'}),400
    if start==end: return jsonify({'error':'Start and destination must be different'}),400
    if not compile_engine(): return jsonify({'error':'C compiler not found. Install GCC (MinGW-w64) and run setup.bat.'}),500
    args=[EXE,str(start),str(end)]+[str(r['traffic']) for r in roads]
    try:
        result=subprocess.run(args,capture_output=True,text=True,check=True,timeout=5)
        return jsonify(__import__('json').loads(result.stdout))
    except Exception as e: return jsonify({'error':'Route engine failed: '+str(e)}),500
if __name__=='__main__':
    print('Smart Traffic system: http://127.0.0.1:5000')
    app.run(host='127.0.0.1',port=5000,debug=True)
