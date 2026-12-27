import cv2, numpy as np, tkinter as tk          # Line 1:  Core libs: OpenCV, NumPy, Tkinter GUI
from tkinter import filedialog, messagebox       # Line 2:  File dialog + warning popup
from PIL import Image, ImageTk                   # Line 3:  Pillow: convert cv2 arrays → Tkinter photos

BG,PANEL,ACC,TXT = "#0d0d0d","#1a1a1a","#00ff99","#c0c0c0"  # Line 5: Dark-terminal colour palette

def process(img, op, k, sig, t1, t2, alpha, beta, clip):    # Line 7:  Single dispatcher for all 7 ops
    k = k | 1                                                # Line 8:  Bitwise OR → always odd kernel
    if op==0: return cv2.GaussianBlur(img,(k,k),sig)         # Line 9:  Gaussian blur: weighted avg kernel
    if op==1: return cv2.medianBlur(img,k)                   # Line 10: Median blur: sorts neighbourhood
    if op==2: return cv2.bilateralFilter(img,k,sig,sig)      # Line 11: Bilateral: smooth + edge-safe
    if op==3:                                                # Line 12: Sobel edge detection
        g = cv2.cvtColor(img,cv2.COLOR_BGR2GRAY)             # Line 13: Convert to grayscale first
        mx = cv2.magnitude(cv2.Sobel(g,cv2.CV_64F,1,0,ksize=3),  # Line 14: Gradient X
                           cv2.Sobel(g,cv2.CV_64F,0,1,ksize=3))  # Line 15: Gradient Y → magnitude
        return cv2.cvtColor(np.uint8(np.clip(mx,0,255)),cv2.COLOR_GRAY2BGR)  # Line 16: Back to BGR
    if op==4:                                                # Line 17: Canny edge detection
        return cv2.cvtColor(cv2.Canny(cv2.cvtColor(img,     # Line 18: Grayscale → Canny
            cv2.COLOR_BGR2GRAY),t1,t2),cv2.COLOR_GRAY2BGR)  # Line 19: Dual threshold, back to BGR
    if op==5: return cv2.convertScaleAbs(img,alpha=alpha/10,beta=beta) # Line 20: Manual contrast: α·p+β
    l,a,b = cv2.split(cv2.cvtColor(img,cv2.COLOR_BGR2LAB))  # Line 21: CLAHE: split LAB channels
    return cv2.cvtColor(cv2.merge((cv2.createCLAHE(          # Line 22: Apply CLAHE on L (lightness)
        clip/10,(8,8)).apply(l),a,b)),cv2.COLOR_LAB2BGR)     # Line 23: Merge & convert back to BGR

class App:                                                   # Line 25: Main GUI application class
    def __init__(self,root):                                 # Line 26: Constructor builds entire UI
        root.title("VISION LAB"); root.configure(bg=BG); root.geometry("1020x680") # Line 27: Window setup
        self.img = None; self.res = None                     # Line 28: Placeholders: loaded & result image
        tk.Frame(root,bg=ACC,height=3).pack(fill=tk.X)      # Line 29: Accent top-border strip
        tk.Label(root,text="◈  VISION LAB  —  Image Filtering & Enhancement",    # Line 30: Title
                 bg=BG,fg=ACC,font=("Courier",14,"bold")).pack(pady=5)            # Line 31: Title style

        top=tk.Frame(root,bg=BG); top.pack(fill=tk.X,padx=12,pady=4)            # Line 33: Top toolbar
        tk.Button(top,text="▶  LOAD IMAGE",command=self.load,bg=ACC,fg=BG,       # Line 34: Load button
                  font=("Courier",10,"bold"),relief=tk.FLAT,padx=8,              # Line 35: Button style
                  cursor="hand2").pack(side=tk.LEFT,padx=(0,6))                  # Line 36: Place left
        tk.Button(top,text="💾  SAVE RESULT",command=self.save,bg="#1a6b4a",fg="white", # Line 37: Save btn
                  font=("Courier",10,"bold"),relief=tk.FLAT,padx=8,              # Line 38: Match style
                  cursor="hand2").pack(side=tk.LEFT,padx=(0,10))                 # Line 39: Place left
        self.op=tk.IntVar()                                  # Line 37: Tracks selected operation (0-6)
        OPS=["Gaussian Blur","Median Blur","Bilateral","Sobel","Canny","Contrast","CLAHE"] # Line 38: Op names
        for i,o in enumerate(OPS):                          # Line 39: Build pill-style radio buttons
            tk.Radiobutton(top,text=o,variable=self.op,value=i,command=self.update, # Line 40: Radio btn
                bg=BG,fg=TXT,selectcolor=PANEL,font=("Courier",9),               # Line 41: Styling
                indicatoron=0,relief=tk.FLAT,padx=7,pady=3,                      # Line 42: Pill look
                cursor="hand2").pack(side=tk.LEFT,padx=2)                        # Line 43: Row left

        sf=tk.Frame(root,bg=PANEL,pady=5); sf.pack(fill=tk.X,padx=12,pady=3)    # Line 45: Sliders panel
        self.sv={}                                           # Line 46: Dict to hold slider widgets
        PARAMS=[("Kernel",3,51,15),("Sigma",0,150,0),("Thresh-1",0,500,100),    # Line 47: Slider configs
                ("Thresh-2",0,500,200),("Alpha×10",1,50,15),("Beta",-150,150,0),# Line 48: (label,lo,hi,default)
                ("Clip×10",5,100,20)]                                            # Line 49: 7 sliders total
        for lbl,lo,hi,df in PARAMS:                         # Line 50: Build each slider dynamically
            c=tk.Frame(sf,bg=PANEL); c.pack(side=tk.LEFT,expand=True,padx=3)    # Line 51: Column frame
            tk.Label(c,text=lbl,bg=PANEL,fg=ACC,font=("Courier",8,"bold")).pack() # Line 52: Slider label
            s=tk.Scale(c,from_=lo,to=hi,orient=tk.HORIZONTAL,bg=PANEL,fg=TXT,   # Line 53: Slider widget
                       highlightthickness=0,troughcolor="#2a2a2a",               # Line 54: Track colour
                       activebackground=ACC,length=112,font=("Courier",8),       # Line 55: Accent on drag
                       command=lambda _:self.update()); s.set(df); s.pack()      # Line 56: Live callback
            self.sv[lbl]=s                                   # Line 57: Store reference by label

        dp=tk.Frame(root,bg=BG); dp.pack(fill=tk.BOTH,expand=True,padx=12,pady=4) # Line 59: Display row
        for attr,title in[("lo","◈  ORIGINAL"),("lr","◈  RESULT")]:             # Line 60: Two panels
            pf=tk.Frame(dp,bg=PANEL); pf.pack(side=tk.LEFT,expand=True,fill=tk.BOTH,padx=4) # Line 61: Panel
            tk.Label(pf,text=title,bg=PANEL,fg=ACC,font=("Courier",10,"bold")).pack(pady=3) # Line 62: Header
            lbl=tk.Label(pf,bg=PANEL,text="—  no image loaded  —",fg="#555",font=("Courier",9)) # Line 63
            lbl.pack(expand=True,fill=tk.BOTH,padx=3,pady=3); setattr(self,attr,lbl)  # Line 64: Attach

        self.status=tk.Label(root,text="  Load a .jpg / .jpeg / .png image to begin", # Line 66: Status bar
                             bg=PANEL,fg=ACC,font=("Courier",9),anchor=tk.W,padx=10,pady=3) # Line 67
        self.status.pack(fill=tk.X,padx=12,pady=(0,6))      # Line 68: Full-width at bottom

    def load(self):                                          # Line 70: Open file dialog
        p=filedialog.askopenfilename(filetypes=[("Images","*.jpg *.jpeg *.png")]) # Line 71: Filtered types
        if p: self.img=cv2.imread(p); self.update()         # Line 72: Read image, trigger display

    def update(self):                                        # Line 74: Called on every slider/op change
        if self.img is None: return                          # Line 75: Guard: nothing loaded yet
        g=self.sv                                            # Line 76: Shorthand for slider dict
        k,sig,t1,t2 = g["Kernel"].get(),g["Sigma"].get(),g["Thresh-1"].get(),g["Thresh-2"].get() # Line 77
        alpha,beta,clip = g["Alpha×10"].get(),g["Beta"].get(),g["Clip×10"].get()  # Line 78: Get values
        res = process(self.img,self.op.get(),k,sig,t1,t2,alpha,beta,clip)         # Line 79: Run operation
        self.res = res                                                             # Line 80: Store result for saving
        self._show(self.img,self.lo); self._show(res,self.lr)                     # Line 81: Render both
        OPS=["Gaussian Blur","Median Blur","Bilateral","Sobel","Canny","Contrast","CLAHE"] # Line 81: Names
        self.status.config(text=f"  ✔  {OPS[self.op.get()]}   |   k={k|1}   σ={sig}" # Line 82: Status
            f"   t1={t1}   t2={t2}   α={alpha/10:.1f}   β={beta}   clip={clip/10:.1f}") # Line 83

    def save(self):                                          # Save: write result image to disk
        if self.res is None:                                 # Guard: nothing processed yet
            messagebox.showwarning("No Result","Process an image first before saving."); return
        OPS=["Gaussian","Median","Bilateral","Sobel","Canny","Contrast","CLAHE"]  # Op name list
        default=f"{OPS[self.op.get()]}_result.png"           # Smart default filename
        path=filedialog.asksaveasfilename(defaultextension=".png",initialfile=default, # OS save dialog
            filetypes=[("PNG","*.png"),("JPEG","*.jpg"),("All Files","*.*")])     # Format choices
        if path: cv2.imwrite(path,self.res)                  # OpenCV writes BGR array to file
        if path: self.status.config(text=f"  ✔  Saved → {path}")  # Confirm path in status bar

    def _show(self,img,lbl):                                 # Resize & display image in label
        lbl.update_idletasks()                               # Line 86: Force geometry calculation
        W,H = max(lbl.winfo_width(),380),max(lbl.winfo_height()-10,260)  # Line 87: Available space
        h,w = img.shape[:2]; sc=min(W/w,H/h)                # Line 88: Uniform scale factor
        nw,nh = int(w*sc),int(h*sc)                         # Line 89: New width/height
        tk_img=ImageTk.PhotoImage(Image.fromarray(           # Line 90: Convert to PhotoImage
            cv2.cvtColor(cv2.resize(img,(nw,nh)),cv2.COLOR_BGR2RGB))) # Line 91: BGR→RGB, resize
        lbl.config(image=tk_img,text=""); lbl.image=tk_img   # Line 92: Display & prevent GC

root=tk.Tk(); App(root); root.mainloop()                     # Line 94: Launch application