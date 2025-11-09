#include <bits/stdc++.h>
#include <dirent.h>
#include <unistd.h>
#include <signal.h>
#include <sys/select.h>
using namespace std;

struct CpuSnap { unsigned long long user,nice,system,idle,iowait,irq,softirq,steal;
    unsigned long long total() const { return user+nice+system+idle+iowait+irq+softirq+steal; }
};

CpuSnap read_cpu() {
    ifstream f("/proc/stat");
    string line; getline(f,line);
    istringstream iss(line);
    string cpu; CpuSnap s{0};
    iss >> cpu >> s.user >> s.nice >> s.system >> s.idle >> s.iowait >> s.irq >> s.softirq >> s.steal;
    return s;
}

struct ProcInfo {
    int pid;
    string name;
    unsigned long long utime, stime;
    long rss;
    double cpu, mem;
};

bool read_proc_stat(int pid, ProcInfo &p) {
    string path = "/proc/" + to_string(pid) + "/stat";
    ifstream f(path);
    if(!f) return false;
    string line; getline(f, line);
    istringstream iss(line);
    string comm;
    iss >> p.pid >> comm;
    if(comm.size()>2 && comm.front()=='(' && comm.back()==')')
        p.name = comm.substr(1, comm.size()-2);
    for(int i=3;i<=13;i++){ long t; iss>>t; }
    iss >> p.utime >> p.stime;
    for(int i=16;i<=23;i++){ long t; iss>>t; }
    iss >> p.rss;
    return true;
}

vector<int> list_pids() {
    vector<int> res;
    DIR* d = opendir("/proc");
    if(!d) return res;
    dirent* e;
    while((e=readdir(d))) {
        if(e->d_type!=DT_DIR) continue;
        string s = e->d_name;
        if(all_of(s.begin(), s.end(), ::isdigit))
            res.push_back(stoi(s));
    }
    closedir(d);
    return res;
}

unsigned long long total_mem_kb() {
    ifstream f("/proc/meminfo");
    string k; unsigned long long v;
    while(f >> k >> v) {
        if(k=="MemTotal:") return v;
    }
    return 1;
}

int main() {
    system("clear");
    cout << "=== Simple System Monitor Tool (C++) ===\n";
    cout << "Press 'q' to quit, 'k <pid>' to kill a process.\n";
    sleep(1);

    CpuSnap prevCpu = read_cpu();
    unordered_map<int,unsigned long long> prevProc;
    int pageSize = sysconf(_SC_PAGESIZE);
    unsigned long long memTotal = total_mem_kb();

    // initialize process times
    for(int pid : list_pids()) {
        ProcInfo p; if(read_proc_stat(pid,p))
            prevProc[pid] = p.utime + p.stime;
    }

    while(true) {
        this_thread::sleep_for(chrono::seconds(2));
        CpuSnap currCpu = read_cpu();
        unsigned long long cpuDelta = currCpu.total() - prevCpu.total();
        vector<ProcInfo> plist;
        for(int pid : list_pids()) {
            ProcInfo p; if(!read_proc_stat(pid,p)) continue;
            unsigned long long total = p.utime + p.stime;
            unsigned long long old = prevProc.count(pid)?prevProc[pid]:0;
            unsigned long long diff = (total>old)?total-old:0;
            p.cpu = cpuDelta>0 ? (100.0*diff/cpuDelta) : 0;
            p.mem = (p.rss*(pageSize/1024.0))*100.0/memTotal;
            plist.push_back(p);
            prevProc[pid] = total;
        }
        prevCpu = currCpu;

        sort(plist.begin(), plist.end(), [](auto &a,auto &b){return a.cpu>b.cpu;});
        system("clear");
        cout << "PID\t%-CPU\t%-MEM\tNAME\n";
        int shown = 0;
        for(auto &p : plist) {
            cout << p.pid << "\t" << fixed << setprecision(2) << p.cpu
                 << "\t" << p.mem << "\t" << p.name << "\n";
            if(++shown>=20) break;
        }
        cout << "\nCommands: [q] quit  |  [k PID] kill process\n";

        // simple input check
        fd_set set; struct timeval tv{0,0}; FD_ZERO(&set); FD_SET(0,&set);
        int rv = select(1,&set,NULL,NULL,&tv);
        if(rv>0) {
            string cmd; getline(cin, cmd);
            if(cmd=="q") break;
            if(cmd.size()>1 && cmd[0]=='k') {
                istringstream iss(cmd); string k; int pid;
                iss >> k >> pid;
                if(pid>0) {
                    int r = kill(pid, SIGTERM);
                    if(r==0) cout << "Process " << pid << " killed.\n";
                    else perror("kill");
                    this_thread::sleep_for(chrono::seconds(1));
                }
            }
        }
    }
    return 0;
}

