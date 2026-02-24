import customtkinter as ctk
import serial, time, math
from matplotlib.figure import Figure
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg

PORTA = "/dev/ttyACM0"
BAUD = 9600

arduino = None
estado = [0]*2
dados = {"V":[], "I":[], "T":[], "RPM":[]}

# ================= SERIAL =================
def conectar():
    global arduino
    try:
        arduino = serial.Serial(PORTA, BAUD, timeout=0.1)
        time.sleep(2)
        lbl_status.configure(text="ONLINE", text_color="green")
        print("online")
    except Exception as e:
        lbl_status.configure(text="OFFLINE", text_color="red")
        print(f"Error: {e}")


def enviar(cmd):
    if arduino and arduino.is_open:
        arduino.write((cmd + "\n").encode())

def ler():
    if arduino and arduino.in_waiting:
        return arduino.readline().decode(errors="ignore").strip()

def fechar():
    try:
        if arduino and arduino.is_open:
            enviar("CMD:MODO:MANUAL")
            arduino.close()
    except:
        pass
    app.destroy()

# ================= RELÉS =================
def toggle(i):
    if estado[i] == 0:
        enviar(f"CMD:RELE{i+1}:ON")
        estado[i] = 1
        btns[i].configure(text=f"Relé {i+1} ON", fg_color="green")
    else:
        enviar(f"CMD:RELE{i+1}:OFF")
        estado[i] = 0
        btns[i].configure(text=f"Relé {i+1} OFF", fg_color="gray")

# ================= DADOS =================
def seguro(x):
    if math.isnan(x) or abs(x) > 1e6:
        return 0
    return x

def processar(l):
    if not l.startswith("V:"):
        print("TEST")
        return

    p = l.replace(":",",").split(",")

    if len(p) < 4:
        return

    try:
        vals = {
            "V":   seguro(float(p[1])),
            "I":   seguro(float(p[3])),
            "T":   seguro(float(p[5])),
            "RPM": seguro(float(p[7]))
        }
    except:
        return

    lbl_v.configure(text=f"{vals['V']:.3f} V")
    lbl_i.configure(text=f"{vals['I']:.3f} A")
    lbl_t.configure(text=f"{vals['T']:.3f} °C")
    lbl_rpm.configure(text=f"{vals['RPM']:.0f}")

    for k in vals:
        dados[k].append(vals[k])
        if len(dados[k]) > 200:
            dados[k].pop(0)

# ================= CALIBRAÇÃO =================
def calibrar(tipo, ref=None):
    buf = []
    ini = time.time()

    while time.time() - ini < 2:
        l = ler()
        if l and l.startswith("V:"):
            p = l.replace(":",",").split(",")
            try:
                buf.append(float(p[3] if tipo != "V" else p[1]))
            except:
                pass

    if not buf:
        return

    media = sum(buf) / len(buf)
    if media == 0:
        return

    if tipo == "IZERO":
        enviar(f"CMD:CAL:IZERO:{media}")

    if tipo == "I":
        enviar(f"CMD:CAL:KI:{ref/media}")

    if tipo == "V":
        enviar(f"CMD:CAL:KV:{ref/media}")

# ================= GUI =================
ctk.set_appearance_mode("dark")
app = ctk.CTk()
app.geometry("1500x900")
app.title("Supervisório de Soldagem")
app.protocol("WM_DELETE_WINDOW", fechar)

top = ctk.CTkFrame(app)
top.pack(fill="x", padx=10, pady=10)

lbl_status = ctk.CTkLabel(top, text="OFFLINE", font=("Arial",18,"bold"))
lbl_status.pack(side="left", padx=20)

ctk.CTkButton(top, text="Conectar", command=conectar).pack(side="right", padx=20)

left = ctk.CTkFrame(app, width=320)
left.pack(side="left", fill="y", padx=10)

ctk.CTkLabel(left, text="MODOS").pack()
ctk.CTkButton(left, text="Manual", command=lambda: enviar("CMD:MODO:MANUAL")).pack(fill="x")
ctk.CTkButton(left, text="SMAW", command=lambda: enviar("CMD:MODO:SMAW")).pack(fill="x")
ctk.CTkButton(left, text="MIG/MAG", command=lambda: enviar("CMD:MODO:MIG")).pack(fill="x")

ctk.CTkLabel(left, text="RELÉS").pack(pady=10)
btns=[]
for i in range(2):
    b = ctk.CTkButton(left, text=f"Relé {i+1} OFF",
                      fg_color="gray",
                      command=lambda i=i: toggle(i))
    b.pack(fill="x", pady=3)
    btns.append(b)

ctk.CTkLabel(left, text="CALIBRAÇÃO").pack(pady=10)
ctk.CTkButton(left, text="IZERO", command=lambda: calibrar("IZERO")).pack(fill="x")

ent_i = ctk.CTkEntry(left, placeholder_text="I ref (A)")
ent_i.pack(fill="x")
ctk.CTkButton(left, text="ISPAN",
              command=lambda: calibrar("I", float(ent_i.get()))).pack(fill="x")

ent_v = ctk.CTkEntry(left, placeholder_text="V ref (V)")
ent_v.pack(fill="x")
ctk.CTkButton(left, text="VSPAN",
              command=lambda: calibrar("V", float(ent_v.get()))).pack(fill="x")

center = ctk.CTkFrame(app)
center.pack(fill="both", expand=True, padx=10)

indic = ctk.CTkFrame(center)
indic.pack(fill="x")

def ind(nome):
    f=ctk.CTkFrame(indic)
    f.pack(side="left", expand=True)
    ctk.CTkLabel(f, text=nome).pack()
    l=ctk.CTkLabel(f, text="0", font=("Arial",24,"bold"))
    l.pack()
    return l

lbl_v   = ind("Tensão")
lbl_i   = ind("Corrente")
lbl_t   = ind("Temperatura")
lbl_rpm = ind("RPM")

fig = Figure(figsize=(5,8), dpi=80, facecolor='#2b2b2b')
axs = [fig.add_subplot(5,1,i+1) for i in range(5)]
fig.tight_layout(pad=2.0)

linhas_grafico = {}
chaves = ["V", "I", "T", "RPM"]
cores = ["cyan", "yellow", "lime", "orange", "magenta"]

for ax, k, cor in zip(axs, chaves, cores):
    ax.set_facecolor('#1e1e1e')
    ax.tick_params(colors='white')
    ax.set_ylabel(k, color='white')
    line, = ax.plot([], [], color=cor, lw=1.5)
    linhas_grafico[k] = line
    ax.set_xlim(0, 100)
    # Ajuste inicial de escala Y
    ax.set_ylim(0, 100) 

canvas_obj = FigureCanvasTkAgg(fig, center) # Nome alterado para evitar conflito com classe
canvas_obj.get_tk_widget().pack(fill="both", expand=True)

def atualizar_loop():
    # Lê todas as linhas pendentes para limpar o buffer serial
    while arduino and arduino.in_waiting:
        linha = ler()
        if linha: processar(linha)
    app.after(20, atualizar_loop) # 50 vezes por segundo

def atualizar_graficos():
    for k in chaves:
        y_data = dados[k]
        x_data = list(range(len(y_data)))
        linhas_grafico[k].set_data(x_data, y_data)
        
        # Auto-escala do eixo Y para cada gráfico
        if y_data:
            min_y, max_y = min(y_data), max(y_data)
            axs[chaves.index(k)].set_ylim(min_y * 0.9, max_y * 1.1 + 0.1)
            axs[chaves.index(k)].set_xlim(0, 100)

    canvas_obj.draw_idle() # Agora chamado corretamente no objeto
    app.after(200, atualizar_graficos)

atualizar_loop()
atualizar_graficos()
app.mainloop()
