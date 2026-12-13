using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Windows.Threading;
using System.IO.Ports;
using Microsoft.Win32;
using System.IO;
using static System.IO.Path;
using COMAgent.Native.Engines;
using COMAgent.Native;

namespace COMAgent.app
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    /// 
    public partial class MainWindow : Window
    {
        private SerialAsyncEngine? _serial;
        private bool IsConnected => _serial != null;

        private readonly DispatcherTimer _rxTimer = new()
        {
            Interval = TimeSpan.FromMilliseconds(20)
        };
        private readonly byte[] _rxBuffer = new byte[1024];

        private void SerialConnect_Click(object sender, RoutedEventArgs e)
        {
            if (_serial == null)
            {
                if (SerialComSelect.SelectedItem is not string serialPort)
                {
                    SerialReceiveMessageUpdate("Please select a COM port.");
                    return;
                }

                if (SerialBaudRateSelect.SelectedItem is not uint baudRate
                    || baudRate == 0)
                {
                    SerialReceiveMessageUpdate("Please select a valid baud rate.");
                    return;
                }

                if (!uint.TryParse(SerialTimeoutTextBox.Text, out uint timeout) || timeout == 0)
                {
                    SerialReceiveMessageUpdate("Please enter a valid timeout value.");
                    return;
                }

                var serial = new SerialAsyncEngine(serialPort, baudRate, timeout);


                if (!serial.Connect())
                {
                    uint error = serial.GetLastError();
                    serial.Dispose();
                    SerialReceiveMessageUpdate("Failed to connect to serial port.");
                    return;
                }

                SerialReceiveMessageUpdate($"Connected to serial port {serialPort}.");
                _serial = serial;
                _rxTimer.Start();
            }
            else 
            {
                _rxTimer.Stop();
                _serial?.Disconnect();
                _serial?.Dispose();
                _serial = null;
                SerialReceiveMessageUpdate("Disconnected from serial port.");
            }
            SerialUpdateStatus();
        }

        private void SerialRefreshButton_Click(object sender, RoutedEventArgs e)
        {
            SerialRefreshComPorts();
        }

        private void SerialSendMessage_Click(object sender, RoutedEventArgs e)
        {
            string message = SerialSendTextBox.Text;
            byte[] data;
            if (string.IsNullOrEmpty(message))
            {
                SerialReceiveMessageUpdate("Please enter a message to send.");
                return;
            }

            if (SerialTxHexCheckBox.IsChecked == true)
            {
                try
                {
                    data = Convert.FromHexString(message.Replace(" ", ""));
                }
                catch (FormatException)
                {
                    SerialReceiveMessageUpdate("Message could not be converted to HEX");
                    return;
                }
            }
            else
            {
                data = Encoding.UTF8.GetBytes(message);
            }

            if (_serial == null)
            {
                SerialReceiveMessageUpdate("Serial port is not connected.");
                return;
            }

            if (_serial?.Send(data) == true)
            {
                SerialSendTextBox.Clear();
            }
            else
            {
                SerialReceiveMessageUpdate("Failed to send message.");
            }
        }

        private void SerialReceiveMessage(object? sender, EventArgs e)
        {
            if (_serial == null) return;

            if (_serial.Receive(_rxBuffer, out nuint bytesRead))
            {
                string message;
                if (SerialRxHexCheckBox.IsChecked == true)
                {
                    int count = (int)bytesRead;
                    string hex = BitConverter.ToString(_rxBuffer, 0, count).Replace("-", " ");
                    string decimalValues = string.Join(" ", _rxBuffer.Take(count));

                    message = $"{hex} ({decimalValues})";
                }
                else
                {
                    message = Encoding.UTF8.GetString(_rxBuffer, 0, (int)bytesRead);
                }

                SerialReceiveMessageUpdate(message);
            }
        }

        private void SerialSaveLog_Click(object sender, RoutedEventArgs e)
        {
            SaveFileDialog saveFileDialog = new SaveFileDialog
            {
                Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*",
                Title = "Save Serial Log"
            };
            if (saveFileDialog.ShowDialog() == true)
            {
                try
                {
                    File.WriteAllText(saveFileDialog.FileName, SerialReceiveLog.Text);
                    SerialReceiveMessageUpdate($"Log saved to {saveFileDialog.FileName}");
                }
                catch (Exception ex)
                {
                    SerialReceiveMessageUpdate($"Failed to save log: {ex.Message}");
                }
            }
        }

        private void SerialClearLog_Click(object sender, RoutedEventArgs e)
        {
            SerialReceiveLog.Clear();
        }

        private void SerialReceiveMessageUpdate(string message)
        {
            SerialReceiveLog.AppendText(message + Environment.NewLine);
            SerialReceiveLog.ScrollToEnd();
        }

        private void SerialUpdateStatus()
        {
            bool connected = IsConnected;

            SerialConnectButton.Content = connected
                ? "Disconnect"
                : "Connect";

            SerialComSelect.IsEnabled = !connected;
            SerialBaudRateSelect.IsEnabled = !connected;
            SerialTimeoutTextBox.IsEnabled = !connected;
            SerialRefreshButton.IsEnabled = !connected;

            SerialSendTextBox.IsEnabled = connected;
            SerialSendButton.IsEnabled = connected;
            SerialTxHexCheckBox.IsEnabled = connected;
            SerialRxHexCheckBox.IsEnabled = connected;
        }

        private void SerialRefreshComPorts()
        {
            string? selectedPort = SerialComSelect.SelectedItem as string;

            string[] ports = SerialPort.GetPortNames();

            SerialComSelect.ItemsSource = ports;

            if (ports.Contains(selectedPort))
            {
                SerialComSelect.SelectedItem = selectedPort;
            }
            else if (ports.Length > 0)
            {
                SerialComSelect.SelectedIndex = 0;
            }
        }

        private void MainWindow_Closed(object? sender, EventArgs e)
        {
            _rxTimer.Stop();
            _serial?.Dispose();
            _serial = null;
        }

        public MainWindow()
        {
            InitializeComponent();
            _rxTimer.Tick += SerialReceiveMessage;

            SerialRefreshComPorts();
            SerialBaudRateSelect.ItemsSource = new uint[]
            {
                9600, 115200
            };

            SerialBaudRateSelect.SelectedItem = 115200U;
            SerialTimeoutTextBox.Text = "8";
        }

    }
}