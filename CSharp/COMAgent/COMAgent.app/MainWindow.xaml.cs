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
        private ICommunicator? _connection;
        private bool IsConnected => _connection != null;

        private readonly DispatcherTimer _rxTimer = new()
        {
            Interval = TimeSpan.FromMilliseconds(20)
        };
        private readonly byte[] _rxBuffer = new byte[1024];

        private void SerialConnect_Click(object sender, RoutedEventArgs e)
        {
            if (_connection == null)
            {
                if (SerialComSelect.SelectedItem is not string serialPort)
                {
                    ReceiveMessageUpdate("Please select a COM port.");
                    return;
                }

                if (SerialBaudRateSelect.SelectedItem is not uint baudRate
                    || baudRate == 0)
                {
                    ReceiveMessageUpdate("Please select a valid baud rate.");
                    return;
                }

                if (!uint.TryParse(SerialTimeoutTextBox.Text, out uint timeout) || timeout == 0)
                {
                    ReceiveMessageUpdate("Please enter a valid timeout value.");
                    return;
                }

                var serial = new SerialAsyncEngine(serialPort, baudRate, timeout);


                if (!serial.Connect())
                {
                    uint error = serial.GetLastError();
                    serial.Dispose();
                    ReceiveMessageUpdate("Failed to connect to serial port.");
                    return;
                }

                ReceiveMessageUpdate($"Connected to serial port {serialPort}.");
                _connection = serial;
                _rxTimer.Start();
            }
            else 
            {
                _rxTimer.Stop();
                _connection?.Disconnect();
                _connection?.Dispose();
                _connection = null;
                ReceiveMessageUpdate("Disconnected from serial port.");
            }
            SerialUpdateStatus();
        }

        private void TcpConnect_Click(object sender, RoutedEventArgs e)
        {
            if (_connection == null)
            {
                if (TcpIpAddressTextBox.Text is not string ipAddress)
                {
                    ReceiveMessageUpdate("Please enter a valid IP address.");
                    return;
                }

                if (!uint.TryParse(TcpPortTextBox.Text, out uint port) || port == 0)
                {
                    ReceiveMessageUpdate("Please enter a valid port number.");
                    return;
                }

                if (!uint.TryParse(TcpTimeoutTextBox.Text, out uint timeout) || timeout == 0)
                {
                    ReceiveMessageUpdate("Please enter a valid timeout value.");
                    return;
                }

                var tcp = new TcpAsyncEngine(ipAddress, port, timeout);


                if (!tcp.Connect())
                {
                    uint error = tcp.GetLastError();
                    tcp.Dispose();
                    ReceiveMessageUpdate("Failed to connect to TCP server.");
                    return;
                }

                ReceiveMessageUpdate($"Connected to TCP server {ipAddress}:{port}.");
                _connection = tcp;
                _rxTimer.Start();
            }
            else
            {
                _rxTimer.Stop();
                _connection?.Disconnect();
                _connection?.Dispose();
                _connection = null;
                ReceiveMessageUpdate("Disconnected from TCP server.");
            }
            TcpUpdateStatus();
        }

        private void SerialRefreshButton_Click(object sender, RoutedEventArgs e)
        {
            SerialRefreshComPorts();
        }

        private void SendMessage_Click(object sender, RoutedEventArgs e)
        {
            string message = SendTextBox.Text;
            byte[] data;
            if (string.IsNullOrEmpty(message))
            {
                ReceiveMessageUpdate("Please enter a message to send.");
                return;
            }

            if (TxHexCheckBox.IsChecked == true)
            {
                try
                {
                    data = Convert.FromHexString(message.Replace(" ", ""));
                }
                catch (FormatException)
                {
                    ReceiveMessageUpdate("Message could not be converted to HEX");
                    return;
                }
            }
            else
            {
                data = Encoding.UTF8.GetBytes(message);
            }

            if (_connection == null)
            {
                ReceiveMessageUpdate("No connection is established.");
                return;
            }

            if (_connection.Send(data))
            {
                SendTextBox.Clear();
            }
            else
            {
                ReceiveMessageUpdate("Failed to send message.");
            }
        }

        private void ReceiveMessage(object? sender, EventArgs e)
        {
            if (_connection == null) return;

            if (_connection.Receive(_rxBuffer, out nuint bytesRead))
            {
                string message;
                if (RxHexCheckBox.IsChecked == true)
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

                ReceiveMessageUpdate(message);
            }
        }

        private void SaveLog_Click(object sender, RoutedEventArgs e)
        {
            SaveFileDialog saveFileDialog = new SaveFileDialog
            {
                Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*",
                Title = "Save Log"
            };
            if (saveFileDialog.ShowDialog() == true)
            {
                try
                {
                    File.WriteAllText(saveFileDialog.FileName, ReceiveLog.Text);
                    ReceiveMessageUpdate($"Log saved to {saveFileDialog.FileName}");
                }
                catch (Exception ex)
                {
                    ReceiveMessageUpdate($"Failed to save log: {ex.Message}");
                }
            }
        }

        private void ClearLog_Click(object sender, RoutedEventArgs e)
        {
            ReceiveLog.Clear();
        }

        private void ReceiveMessageUpdate(string message)
        {
            ReceiveLog.AppendText(message + Environment.NewLine);
            ReceiveLog.ScrollToEnd();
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
            TcpIpAddressTextBox.IsEnabled = !connected;
            TcpPortTextBox.IsEnabled = !connected;
            TcpTimeoutTextBox.IsEnabled = !connected;
            TcpConnectButton.IsEnabled = !connected;

            SendTextBox.IsEnabled = connected;
            SendButton.IsEnabled = connected;
            TxHexCheckBox.IsEnabled = connected;
            RxHexCheckBox.IsEnabled = connected;
        }

        private void TcpUpdateStatus()
        {
            bool connected = IsConnected;

            TcpConnectButton.Content = connected
                ? "Disconnect"
                : "Connect";

            SerialComSelect.IsEnabled = !connected;
            SerialBaudRateSelect.IsEnabled = !connected;
            SerialTimeoutTextBox.IsEnabled = !connected;
            SerialRefreshButton.IsEnabled = !connected;
            TcpIpAddressTextBox.IsEnabled = !connected;
            TcpPortTextBox.IsEnabled = !connected;
            TcpTimeoutTextBox.IsEnabled = !connected;
            SerialConnectButton.IsEnabled = !connected;

            SendTextBox.IsEnabled = connected;
            SendButton.IsEnabled = connected;
            TxHexCheckBox.IsEnabled = connected;
            RxHexCheckBox.IsEnabled = connected;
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
            _connection?.Dispose();
            _connection = null;
        }

        public MainWindow()
        {
            InitializeComponent();
            _rxTimer.Tick += ReceiveMessage;

            SerialRefreshComPorts();
            SerialBaudRateSelect.ItemsSource = new uint[]
            {
                9600, 115200
            };

            SerialBaudRateSelect.SelectedItem = 115200U;
            SerialTimeoutTextBox.Text = "8";

            TcpIpAddressTextBox.Text = "127.0.0.1";
            TcpPortTextBox.Text = "5000";
            TcpTimeoutTextBox.Text = "1000";
        }

    }
}