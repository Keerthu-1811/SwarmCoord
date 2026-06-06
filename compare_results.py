import subprocess
import re
import os

def run_simulation(file_name, algo_name):
    print(f"Running {algo_name}...")
    exe_name = file_name.replace(".c", ".exe")
    
    # Compile
    compile_proc = subprocess.run(["gcc", file_name, "-o", exe_name], capture_output=True, text=True)
    if compile_proc.returncode != 0:
        print(f"Error compiling {file_name}: {compile_proc.stderr}")
        return None
    
    # Run
    input_str = "\n" * 20 if "improved" in file_name else None
    try:
        run_proc = subprocess.run([exe_name], input=input_str, capture_output=True, text=True, shell=True)
    except Exception as e:
        print(f"Failed to run {exe_name}: {e}")
        return None
    
    output = run_proc.stdout
    # print(output) # Hard debug
    
    # Extract data using regex
    work = re.search(r"TOTAL_WORK_DONE[:\s]+(\d+)", output)
    energy = re.search(r"TOTAL_ENERGY_SPENT[:\s]+(\d+)", output)
    efficiency = re.search(r"EFFICIENCY[:\s]+([\d.]+)", output)
    
    if not work:
        work = re.search(r"Total Work Done[:\s]+(\d+)", output)
        
    if not work:
        print(f"Warning: Could not find results in {algo_name} output.")
    
    return {
        "Algorithm": algo_name,
        "Total Work": int(work.group(1)) if work else "N/A",
        "Energy Spent": int(energy.group(1)) if energy else "N/A",
        "Efficiency": float(efficiency.group(1)) if efficiency else "N/A"
    }

def main():
    simulations = [
        ("newmain.c", "Baseline (Auction)"),
        ("improved_swarm.c", "Enhanced (MODM/Dynamic)"),
        ("voronoi_swarm.c", "Voronoi (Spatial)"),
        ("ils_swarm.c", "ILS (Refinement)"),
        ("crl_swarm.c", "CRL (Learning)")
    ]
    
    results = []
    for file, name in simulations:
        if os.path.exists(file):
            res = run_simulation(file, name)
            if res:
                results.append(res)
                print(f"RESULT: {res['Algorithm']} | Work: {res['Total Work']} | Energy: {res['Energy Spent']} | Eff: {res['Efficiency']}")
    
    print("\n" + "="*65)
    print(f"{'Algorithm':<25} | {'Work':<6} | {'Energy':<8} | {'Eff.':<6}")
    print("-"*65)
    for r in results:
        # Standardize 'N/A' to strings for formatting
        work = str(r['Total Work'])
        energy = str(r['Energy Spent'])
        eff = f"{r['Efficiency']:.3f}" if isinstance(r['Efficiency'], float) else str(r['Efficiency'])
        
        print(f"{r['Algorithm']:<25} | {work:<6} | {energy:<8} | {eff:<6}")
    print("="*65 + "\n")

if __name__ == "__main__":
    main()
