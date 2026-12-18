import codecs
from pathlib import Path
import customtkinter as ctk
import tkinter as tk
from tkinter import filedialog
from comtool.serial import AsyncSerial
from comtool.tcp import AsyncTCP
import serial.tools.list_ports
import datetime

icon_path = Path(__file__).resolve().parent / "assets" / "favicon.ico"

THEME_BG = "#2b2b2b"
THEME_FG = "#e8e8e8"
THEME_ACCENT = "#4a9eff"
THEME_ACCENT_FG = "#ffffff"
THEME_FIELD_BG = "#3c3c3c"
THEME_FONT_FAMILY = "Segoe UI"
THEME_FONT_SIZE = 11


def apply_theme(root):
    """Apply the project theme to a window. CustomTkinter styles per widget,
    so the widgets themselves carry the rest of the colours."""
    root.configure(fg_color=THEME_BG)


class Application:
    def __init__(self, root):
        self.root = root
        self.is_connected = False
        self.connection_type = 0

        root.title("COMTool")
        root.geometry("520x440")
        root.resizable(width=False, height=False)
        root.update_idletasks()
        root.geometry(
            f"+{(root.winfo_screenwidth() - 520) // 2}"
            f"+{(root.winfo_screenheight() - 440) // 2}"
        )
        apply_theme(root)

        self.serial_select_var = tk.StringVar()
        self.serial_baudrate_select_var = tk.StringVar()
        self.serial_timeout_select_var = tk.StringVar()

        self.tcp_ip_var = tk.StringVar()
        self.tcp_port_var = tk.StringVar()
        self.tcp_timeout_var = tk.StringVar()

        self.send_msg_entry_var = tk.StringVar()
        self.switch_text_hex_var = tk.BooleanVar()
        self.decode_switch_var = tk.BooleanVar()
        self.rx_decoder = codecs.getincrementaldecoder("utf-8")(errors="replace")

        self.notebook2 = ctk.CTkTabview(root, fg_color=THEME_BG, width=520, height=120)
        self.notebook2.add("Serial")
        self.notebook2.add("TCP")
        self.notebook2.place(x=0, y=0)

        """SERIAL SETTINGS"""
        self.serial_select = ctk.CTkComboBox(
            self.notebook2.tab("Serial"),
            values=[""],
            variable=self.serial_select_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="readonly",
        )

        self.serial_select.place(x=20, y=40)

        self.refresh_com()
        self.serial_label = ctk.CTkLabel(
            self.notebook2.tab("Serial"),
            text="Select COM",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.serial_label.place(x=20, y=14)

        self.serial_baudrate_select = ctk.CTkComboBox(
            self.notebook2.tab("Serial"),
            values=["9600", "115200"],
            variable=self.serial_baudrate_select_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="readonly",
        )
        self.serial_baudrate_select.place(x=130, y=40)
        self.serial_baudrate_select_var.set("115200")

        self.serial_baudrate_label = ctk.CTkLabel(
            self.notebook2.tab("Serial"),
            text="Baudrate",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.serial_baudrate_label.place(x=130, y=14)

        self.serial_timeout_select = ctk.CTkEntry(
            self.notebook2.tab("Serial"),
            textvariable=self.serial_timeout_select_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="normal",
        )
        self.serial_timeout_select.place(x=240, y=40)
        self.serial_timeout_select_var.set("8")

        self.serial_timeout_label = ctk.CTkLabel(
            self.notebook2.tab("Serial"),
            text="Timeout",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.serial_timeout_label.place(x=240, y=14)

        self.serial_refresh_com_btn = ctk.CTkButton(
            self.notebook2.tab("Serial"),
            text="Refresh",
            command=self.refresh_com,
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=60,
            height=32,
        )
        self.serial_refresh_com_btn.place(x=350, y=36)

        self.serial_connection_btn = ctk.CTkButton(
            self.notebook2.tab("Serial"),
            text="Disconnect" if self.is_connected else "Connect",
            command=lambda: (
                self.communication_disconnection("Serial")
                if self.is_connected
                else self.communication_connection("Serial")
            ),
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=60,
            height=32,
        )
        self.serial_connection_btn.place(x=430, y=36)

        """TCP SETTINGS"""
        self.tcp_ip_entry = ctk.CTkEntry(
            self.notebook2.tab("TCP"),
            textvariable=self.tcp_ip_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="normal",
        )
        self.tcp_ip_entry.place(x=20, y=40)
        self.tcp_ip_var.set("127.0.0.1")

        self.tcp_ip_label = ctk.CTkLabel(
            self.notebook2.tab("TCP"),
            text="IP address",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.tcp_ip_label.place(x=20, y=14)

        self.tcp_port_entry = ctk.CTkEntry(
            self.notebook2.tab("TCP"),
            textvariable=self.tcp_port_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="normal",
        )
        self.tcp_port_entry.place(x=130, y=40)

        self.tcp_port_label = ctk.CTkLabel(
            self.notebook2.tab("TCP"),
            text="Port",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.tcp_port_label.place(x=130, y=14)
        self.tcp_port_var.set("5000")

        self.tcp_timeout_entry = ctk.CTkEntry(
            self.notebook2.tab("TCP"),
            textvariable=self.tcp_timeout_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=28,
            state="normal",
        )
        self.tcp_timeout_entry.place(x=240, y=40)
        self.tcp_timeout_var.set("1000")

        self.tcp_timeout_label = ctk.CTkLabel(
            self.notebook2.tab("TCP"),
            text="Timeout",
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=90,
            height=26,
        )
        self.tcp_timeout_label.place(x=240, y=14)

        self.tcp_connection_btn = ctk.CTkButton(
            self.notebook2.tab("TCP"),
            text="Disconnect" if self.is_connected else "Connect",
            command=lambda: (
                self.communication_disconnection("TCP")
                if self.is_connected
                else self.communication_connection("TCP")
            ),
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=60,
            height=32,
        )
        self.tcp_connection_btn.place(x=430, y=36)

        """COMMON SECTION"""
        self.section1_separator = ctk.CTkFrame(
            self.root,
            corner_radius=0,
            fg_color="gray70",
            width=520,
            height=2,
        )
        self.section1_separator.place(x=0, y=119)

        self.send_msg_entry = ctk.CTkEntry(
            self.root,
            textvariable=self.send_msg_entry_var,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=390,
            height=30,
            state="disabled",
        )
        self.send_msg_entry.place(x=20, y=140)
        self.send_msg_entry.bind("<Return>", lambda event: self.send_message())

        self.send_btn = ctk.CTkButton(
            self.root,
            text="Send",
            command=self.send_message,
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=60,
            height=32,
            state="disabled",
        )
        self.send_btn.place(x=430, y=138)

        self.section2_separator = ctk.CTkFrame(
            self.root,
            corner_radius=0,
            fg_color="gray70",
            width=520,
            height=2,
        )
        self.section2_separator.place(x=0, y=189)

        self.save_log_btn = ctk.CTkButton(
            self.root,
            text="Save log",
            command=self.on_save_log_btn,
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=96,
            height=32,
            state="disabled",
        )
        self.save_log_btn.place(x=20, y=210)

        self.clear_log_btn = ctk.CTkButton(
            self.root,
            text="Clear log",
            command=self.clear_log,
            fg_color=THEME_ACCENT,
            text_color=THEME_ACCENT_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=96,
            height=32,
            state="disabled",
        )
        self.clear_log_btn.place(x=136, y=210)

        self.receive_msg = ctk.CTkTextbox(
            self.root,
            fg_color=THEME_FIELD_BG,
            text_color=THEME_FG,
            font=ctk.CTkFont(family=THEME_FONT_FAMILY, size=THEME_FONT_SIZE),
            width=470,
            height=166,
            state="disabled",
        )
        self.receive_msg.place(x=20, y=260)

        self.receive_scroll = ctk.CTkScrollbar(
            self.root, orientation="vertical", width=20, height=166
        )
        self.receive_scroll.place(x=470, y=260)

        self.switch_text_hex = ctk.CTkCheckBox(
            self.root,
            text="HEX",
            variable=self.switch_text_hex_var,
            command=self.switch_message_type,
            width=90,
            height=28,
        )
        self.switch_text_hex.place(x=380, y=209)

        self.decode_switch = ctk.CTkCheckBox(
            self.root,
            text="Decode",
            variable=self.decode_switch_var,
            command=self.switch_decode,
            width=90,
            height=28,
        )
        self.decode_switch.place(x=290, y=209)
        self.decode_switch_var.set(1)

        self.receive_scroll.configure(command=self.receive_msg.yview)
        self.receive_msg.configure(yscrollcommand=self.receive_scroll.set)
        self.update_option_state()

    def _log_append(self, text):
        self.receive_msg.configure(state="normal")
        self.receive_msg.insert("end", text)
        self.receive_msg.insert("end", "\n")
        self.receive_msg.configure(state="disabled")
        self.receive_msg.see("end")

    def _log_clear(self):
        self.receive_msg.configure(state="normal")
        self.receive_msg.delete("1.0", "end")
        self.receive_msg.configure(state="disabled")

    def update_connection_state(self, mode="Serial"):
        connected = self.is_connected
        if mode == "TCP":
            self.tcp_ip_entry.configure(state="disabled" if connected else "normal")
            self.tcp_port_entry.configure(state="disabled" if connected else "normal")
            self.tcp_timeout_entry.configure(
                state="disabled" if connected else "normal"
            )
            self.tcp_connection_btn.configure(
                text="Disconnect" if connected else "Connect", state="normal"
            )
            self.serial_select.configure(state="disabled" if connected else "readonly")
            self.serial_baudrate_select.configure(
                state="disabled" if connected else "readonly"
            )
            self.serial_timeout_select.configure(
                state="disabled" if connected else "normal"
            )
            self.serial_refresh_com_btn.configure(
                state="disabled" if connected else "normal"
            )
            self.serial_connection_btn.configure(
                state="disabled" if connected else "normal"
            )

        elif mode == "Serial":
            self.serial_select.configure(state="disabled" if connected else "readonly")
            self.serial_baudrate_select.configure(
                state="disabled" if connected else "readonly"
            )
            self.serial_timeout_select.configure(
                state="disabled" if connected else "normal"
            )
            self.serial_refresh_com_btn.configure(
                state="disabled" if connected else "normal"
            )
            self.serial_connection_btn.configure(
                text="Disconnect" if connected else "Connect", state="normal"
            )
            self.tcp_connection_btn.configure(
                state="disabled" if connected else "normal"
            )

        self.send_msg_entry.configure(state="normal" if connected else "disabled")
        self.send_btn.configure(state="normal" if connected else "disabled")
        self.send_msg_entry.bind(
            "<Return>", lambda event: self.send_message() if connected else None
        )
        self.clear_log_btn.configure(state="normal" if connected else "disabled")
        self.save_log_btn.configure(state="normal" if connected else "disabled")
        self.update_option_state()

    def on_save_log_btn(self):
        path = filedialog.asksaveasfilename(
            defaultextension=".txt",
            filetypes=[("Text files", "*.txt"), ("All files", "*.*")],
            initialfile="log_{}".format(
                datetime.datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
            ),
        )
        if not path:
            self._log_append("Save operation cancelled.")
            return
        with open(path, "w") as f:
            f.write(self.receive_msg.get("1.0", "end-1c"))
        self._log_append(f"Log saved to {path}.")

    def refresh_com(self):
        serial_ports = [port.device for port in serial.tools.list_ports.comports()]
        selected_port = self.serial_select_var.get()
        self.serial_select.configure(values=serial_ports)

        if not serial_ports:
            self.serial_select_var.set("")
            self._log_append("No COM ports found.")
        elif selected_port not in serial_ports:
            self.serial_select_var.set(serial_ports[0])

    def communication_connection(self, mode="Serial"):
        if not self.is_connected:
            if mode == "TCP":
                if not self.tcp_ip_var.get():
                    self._log_append("No IP address entered.")
                    return
                if not self.tcp_port_var.get():
                    self._log_append("No port selected.")
                    return
                if not self.tcp_timeout_var.get():
                    self._log_append("No timeout selected.")
                    return
                self.connection = AsyncTCP(
                    ip=self.tcp_ip_var.get(),
                    port=int(self.tcp_port_var.get()),
                    timeout=int(self.tcp_timeout_var.get()),
                )
            elif mode == "Serial":
                if not self.serial_select_var.get():
                    self._log_append("No COM port selected.")
                    return
                if not self.serial_baudrate_select_var.get():
                    self._log_append("No baudrate selected.")
                    return
                if not self.serial_timeout_select_var.get():
                    self._log_append("No timeout selected.")
                    return
                self.connection = AsyncSerial(
                    port=self.serial_select_var.get(),
                    baudrate=int(self.serial_baudrate_select_var.get()),
                    timeout=int(self.serial_timeout_select_var.get()),
                )
            if self.connection.connect() != 0:
                self._log_append(f"Failed to connect to the {mode} port.")
                self.connection = None
                self.is_connected = False
                return
            self._log_append(
                "Connected to the {} port {}.".format(
                    mode,
                    (
                        self.serial_select_var.get()
                        if mode == "Serial"
                        else f"{self.tcp_ip_var.get()}:{self.tcp_port_var.get()}"
                    ),
                )
            )
            self.is_connected = True
            self.update_connection_state(mode)
            self.root.after(20, self.receive_message)

    def communication_disconnection(self, mode="Serial"):
        if self.is_connected:
            self.connection.disconnect()
            self.connection.close()
            self.connection = None
            self.is_connected = False
            self.update_connection_state(mode)
            self._log_append(f"Disconnected from the {mode} port.")

    def send_message(self):
        if self.is_connected:
            entry = self.send_msg_entry_var.get()
            if self.switch_text_hex_var.get():
                try:
                    message = bytes.fromhex(entry)
                except ValueError:
                    self._log_append(
                        "Invalid HEX: Enter hex bytes, e.g. '48 65 6C 6C 6F' or '48656C6C6F'."
                    )
                    return
            else:
                message = entry.encode()
            if not message:
                return
            self.send_msg_entry_var.set("")
            self.connection.send_async(message)

    def clear_log(self):
        self._log_clear()

    def receive_message(self):
        if self.is_connected:
            buffer = bytearray(1024)
            result, received_size = self.connection.receive_nonblocking(buffer)

            if result == 0:
                if received_size > 0:
                    data = bytes(buffer[:received_size])
                    if self.switch_text_hex_var.get():
                        line = "{} ({})".format(
                            data.hex(" ").upper(), int.from_bytes(data, "big")
                        )
                        if self.decode_switch_var.get():
                            line += "  |  " + self._printable(data)
                        self._log_append(line)
                    else:
                        self._log_append(self.rx_decoder.decode(data))

        self.root.after(20, self.receive_message)

    @staticmethod
    def _printable(data):
        text = data.decode("utf-8", errors="replace")
        return "".join(ch if ch.isprintable() else "." for ch in text)

    def update_option_state(self):
        connected = self.is_connected
        hex_mode = self.switch_text_hex_var.get()
        self.switch_text_hex.configure(state="normal" if connected else "disabled")
        self.decode_switch.configure(
            state="normal" if connected and hex_mode else "disabled"
        )

    def switch_message_type(self):
        self.rx_decoder.reset()
        self.update_option_state()
        if self.switch_text_hex_var.get():
            self._log_append("Switched to HEX mode")
        else:
            self._log_append("Switched to text mode")

    def switch_decode(self):
        if self.decode_switch_var.get():
            self._log_append("Decode enabled")
        else:
            self._log_append("Decode disabled")


if __name__ == "__main__":
    ctk.set_appearance_mode("dark")
    root = ctk.CTk()
    app = Application(root)
    root.iconbitmap(str(icon_path))
    root.mainloop()
