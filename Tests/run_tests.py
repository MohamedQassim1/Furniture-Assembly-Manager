#!/usr/bin/env python3
"""Run the actual C++ console program. Requires Python 3 and compiled binary.
Usage: python3 run_tests.py /path/to/executable [group|all] [output_dir]
No third-party Python packages required. Each group starts a fresh process.
"""
import subprocess,sys,csv,json,pathlib,hashlib
from dataclasses import dataclass
@dataclass
class Step:
    name:str
    inp:list
    expected:str
    evidence:bool=True

def S(name,inp,expected,evidence=True): return Step(name,[str(x) for x in inp],expected,evidence)
def R(i,c,f,t,s='PENDING'):return f'ID: {i} | Customer: {c} | Furniture: {f} | Time: {t} min | Status: {s}'
def C(r,i,n,req,avail):return f'Request: {r} | Component: {i} | Name: {n} | Required: {req} | Available: {avail}'
def lines(*x):return '\n'.join(map(str,x))
def count(r,q,s,l):return lines(*[f'{k}: {v}'+(' (EMPTY)' if not v else '') for k,v in zip(['Total requests','Waiting requests','Completion history entries','Registered components'],[r,q,s,l])])
OK='OK: Operation successful.'; ERR='ERROR: Check ID, values and status.'; EMPTY='EMPTY'; BLOCK='Cannot complete: queue empty or first request not ready.'; NF='Request not found.'; CNF='Component not found.'; HEMPTY='Completion history is empty.'; PEND='ERROR: Cancel the pending request before deleting it.'
def add(i,c='Alex',f='Desk',t=40,evidence=False):return S('Add request '+str(i),[1,i,c,f,t],OK,evidence)
def comp(r,i=1,n='Legs',req=4,avail=4,evidence=False):return S('Add component '+str(r)+'/'+str(i),[8,r,i,n,req,avail],OK,evidence)
def complete(i,evidence=True):return S('Complete FIFO request '+str(i),[15],f'Completed request: {i}',evidence)
def cancel(i,evidence=True):return S('Cancel request '+str(i),[4,i],OK,evidence)
def delete(i,evidence=True):return S('Delete request '+str(i),[5,i],OK,evidence)
G={}
G['01_validation']=[S('Non-numeric menu',['abc'],'ERROR: Invalid number.'),S('Out-of-range menu',[99],'Invalid menu choice.'),S('Negative request ID',[1,-5,'Alex','Desk',30],ERR),S('Zero assembly time',[1,201,'Alex','Desk',0],ERR),S('Time above 1440',[1,201,'Alex','Desk',1441],ERR),S('Whitespace-only customer',[1,201,'   ','Desk',30],ERR),add(201,t=1,evidence=True),S('Duplicate request ID',[1,201,'Alex','Desk',30],ERR),S('Upper valid time',[1,202,'Alex','Desk',1440],OK),S('Count unchanged by failures',[20],count(2,2,0,0))]
G['02_requests_sort']=[add(102,'Alex','Desk',60),add(101,'Sam','Chair',30),add(103,'Lee','Wardrobe',45),S('Search existing request',[3,102],R(102,'Alex','Desk',60)),S('Search missing request',[3,999],NF),S('Update request',[2,102,'Alex','Desk',45],OK),S('Sort by time then ID',[19],lines(R(101,'Sam','Chair',30),R(102,'Alex','Desk',45),R(103,'Lee','Wardrobe',45))),S('FIFO unaffected by sorting',[13],lines(102,101,103)),S('View front request',[14],R(102,'Alex','Desk',45))]
G['03_bst']=[add(300),add(200),add(400),add(350),add(500),S('Preorder before deletion',[7],lines(*[R(i,'Alex','Desk',40) for i in [300,200,400,350,500]])),S('Reject pending deletion',[5,300],PEND),cancel(300,False),delete(300,False),S('Preorder after two-child deletion',[7],lines(*[R(i,'Alex','Desk',40) for i in [350,200,400,500]])),S('Inorder after deletion',[6],lines(*[R(i,'Alex','Desk',40) for i in [200,350,400,500]]),False),S('Deleted key absent',[3,300],NF),S('Queue after deletion',[13],lines(200,400,350,500),False)]
G['04_components']=[add(201),S('Reject negative available quantity',[8,201,1,'Legs',4,-1],ERR),comp(201,evidence=True),S('Reject duplicate composite key',[8,201,1,'Legs',4,4],ERR),comp(201,2,'Screws',8,6,True),S('Update component',[9,201,2,'Screws',8,8],OK),S('Find updated component',[11,201,2],C(201,2,'Screws',8,8)),S('Remove component',[10,201,1],OK),S('Removed component not found',[11,201,1],CNF),S('Traverse remaining components',[12,201],C(201,2,'Screws',8,8)),S('Reject zero required quantity',[8,201,3,'Nails',0,0],ERR,False),S('Reject absent request component',[8,999,1,'Legs',4,4],ERR,False),S('Reject missing component removal',[10,201,99],ERR,False)]
G['05_readiness_fifo']=[add(102,'Alex','Desk',50),add(101,'Sam','Chair',30),comp(102,1,'Legs',4,4),comp(102,2,'Screws',8,6),comp(101,1,'Seat',1,1),S('Block FIFO front with shortage',[15],BLOCK),S('Queue unchanged after refusal',[13],lines(102,101)),S('Replenish front request',[9,102,2,'Screws',8,8],OK),complete(102),complete(101),S('History is LIFO',[16],lines(101,102)),S('Latest completed request',[17],R(101,'Sam','Chair',30,'COMPLETED')),S('Queue drained',[13],EMPTY),S('Integrated state',[20],count(2,0,2,3))]
G['06_history_cleanup']=[add(102,'Alex','Desk',50),add(101,'Sam','Chair',30),comp(102),comp(101),complete(102,False),complete(101,False),S('Reject edit after completion',[2,102,'Alex','Desk',60],ERR),S('Reject component edit after completion',[9,102,1,'Legs',4,9],ERR,False),delete(102),S('Remove non-top history ID',[16],lines(101)),S('Deleted components absent',[12,102],EMPTY),S('Pop latest history',[18],'Removed history entry: 101'),S('Popped request remains completed',[3,101],R(101,'Sam','Chair',30,'COMPLETED')),S('Empty history',[16],EMPTY),S('Counts after cleanup',[20],count(1,0,0,1)),delete(101,False),S('All structures empty',[20],count(0,0,0,0))]
G['07_queue_cancel']=[add(201),add(250),add(400),add(350),add(500),comp(250),cancel(250),S('Middle removal preserves FIFO',[13],lines(201,400,350,500)),cancel(500),S('Rear removal preserves FIFO',[13],lines(201,400,350)),add(600,evidence=True),S('Enqueue after rear removal',[13],lines(201,400,350,600)),S('Cancelled status',[3,250],R(250,'Alex','Desk',40,'CANCELLED')),delete(250),S('Cancelled request components removed',[12,250],EMPTY,False),S('Final counts',[20],count(5,4,0,0))]
G['08_empty_single']=[S('Empty BST',[6],EMPTY,False),S('Empty preorder',[7],EMPTY,False),S('Empty sort',[19],EMPTY,False),S('Empty front',[14],'No waiting requests.'),S('Empty completion',[15],BLOCK),S('Empty peek',[17],HEMPTY),S('Empty pop',[18],HEMPTY),S('Missing deletion',[5,999],NF,False),add(1,t=1,evidence=True),S('No component means not ready',[15],BLOCK),comp(1,1,'Seat',1,1),complete(1),S('Single node queue drained',[13],EMPTY),S('Single node stack pop',[18],'Removed history entry: 1'),delete(1),S('Root and all structures empty',[20],count(0,0,0,0)),add(2,evidence=False),S('Queue reusable after empty',[14],R(2,'Alex','Desk',40),False),cancel(2,False),delete(2,False),S('Clean exit state',[20],count(0,0,0,0),False)]
MENU='\n=== FURNITURE ASSEMBLY REQUEST MANAGER ===\n'
PROMPTS={1:'Request ID: Customer name: Furniture name: Estimated minutes: ',2:'Request ID: Customer name: Furniture name: Estimated minutes: ',3:'Request ID: ',4:'Request ID: ',5:'Request ID: ',8:'Request ID: Component ID: Component name: Required quantity: Available quantity: ',9:'Request ID: Component ID: Component name: Required quantity: Available quantity: ',10:'Request ID: Component ID: ',11:'Request ID: Component ID: ',12:'Request ID: '}

def run(binary,g):
    steps=G[g]; data=lines(*[v for st in steps for v in st.inp],0)+'\n'
    p=subprocess.run([binary],input=data,text=True,capture_output=True,timeout=20)
    chunks=p.stdout.split(MENU)[1:]; rows=[]
    assert len(chunks)==len(steps)+1,(g,len(chunks),len(steps))
    for i,(st,ch) in enumerate(zip(steps,chunks),1):
        a=ch.split('Choice: ',1)[1]; prefix=PROMPTS.get(int(st.inp[0]) if st.inp[0].isdigit() else -1,'')
        if prefix: assert a.startswith(prefix),(g,i,a); a=a[len(prefix):]
        a=a.strip('\n'); rows.append(dict(id=f'{g[:2]}-{i:02d}',group=g,test=st.name,input=' | '.join(st.inp),expected=st.expected,actual=a,outcome='PASS' if a==st.expected else 'FAIL',evidence=st.evidence))
    assert p.returncode==0 and not p.stderr,(g,p.returncode,p.stderr)
    return rows,data,p.stdout

def source_fingerprint():
    root = pathlib.Path(__file__).resolve().parent.parent
    names = ['AssemblySystem.h', 'BST.h', 'LinkedList.h', 'Models.h',
             'Queue.h', 'Sorting.h', 'Stack.h', 'main.cpp']
    if not all((root / name).is_file() for name in names):
        return 'unavailable (source files not beside Tests directory)'
    digest = hashlib.sha256()
    for name in names:
        digest.update(name.encode('utf-8') + b'\0')
        digest.update(hashlib.sha256((root / name).read_bytes()).digest())
    return digest.hexdigest()

def main():
    binary=sys.argv[1]; selection=sys.argv[2] if len(sys.argv)>2 else 'all'; out=pathlib.Path(sys.argv[3]) if len(sys.argv)>3 else None
    groups=list(G) if selection=='all' else [selection]; allrows=[]
    source_hash=source_fingerprint()
    binary_hash=hashlib.sha256(pathlib.Path(binary).read_bytes()).hexdigest()
    for g in groups:
        rows,data,raw=run(binary,g);allrows+=rows
        if out:
            out.mkdir(parents=True,exist_ok=True); (out/(g+'_input.txt')).write_text(data); (out/(g+'_stdout.txt')).write_text(raw)
        print(f'CS212 | FURNITURE ASSEMBLY REQUEST MANAGER | {g}',flush=True)
        print(f'Executed C++ program / binary SHA-256: {binary_hash}')
        print(f'Adjacent source SHA-256: {source_hash} (not proof of binary provenance)')
        print('Selected captured outputs; repeated menus and setup steps omitted.\n')
        for row in rows:
            if row['evidence']:
                print(f"[{row['outcome']}] {row['test']}  |  Input: {row['input']}")
                print(row['actual'])
        print(f"\n{sum(r['outcome']=='PASS' for r in rows)}/{len(rows)} checks passed; exit code 0.",flush=True)
    if out:
        (out/'results.json').write_text(json.dumps(allrows,indent=2))
        with (out/'Test_Cases.csv').open('w',newline='',encoding='utf-8-sig') as f:
            w=csv.DictWriter(f,fieldnames=list(allrows[0]));w.writeheader();w.writerows(allrows)
    print(f"\nTOTAL: {sum(r['outcome']=='PASS' for r in allrows)}/{len(allrows)} PASS",flush=True)
    return 0 if all(r['outcome']=='PASS' for r in allrows) else 1
if __name__=='__main__':sys.exit(main())
