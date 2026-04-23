
namespace SerialControlApp
{
    partial class MainForm
    {
        private ComboBox cmbPort;
        private Label label4;
        private Button btnOpenPort;
        private ComboBox cmbBaudRate;
        private Label label5;
        private GroupBox groupKeys;
        private Button btnDown;
        private Button btnUp;
        private Button btnMode;
        private Button btnEnter;
        private GroupBox groupBeep;
        private TextBox txtBeepCount;
        private Label label3;
        private TextBox txtOffTime;
        private Label label2;
        private TextBox txtOnTime;
        private Label label1;
        private Button btnBeepOff;
        private Button btnBeepOn;
        private GroupBox groupRtc;
        private Button btnSetRtc;
        private DateTimePicker dtpRtc;
        private Button btnSendCurrentTime;

        private void InitializeComponent()
        {
            components = new System.ComponentModel.Container();
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(MainForm));
            groupRtc = new GroupBox();
            btnSendCurrentTime = new Button();
            btnSetRtc = new Button();
            dtpRtc = new DateTimePicker();
            groupBeep = new GroupBox();
            txtBeepCount = new TextBox();
            label3 = new Label();
            txtOffTime = new TextBox();
            label2 = new Label();
            txtOnTime = new TextBox();
            label1 = new Label();
            btnBeepOff = new Button();
            btnBeepOn = new Button();
            groupKeys = new GroupBox();
            btnDown = new Button();
            btnUp = new Button();
            btnMode = new Button();
            btnEnter = new Button();
            label4 = new Label();
            btnOpenPort = new Button();
            label5 = new Label();
            cmbBaudRate = new ComboBox();
            cmbPort = new ComboBox();
            toolTip = new ToolTip(components);
            groupBox1 = new GroupBox();
            groupRtc.SuspendLayout();
            groupBeep.SuspendLayout();
            groupKeys.SuspendLayout();
            groupBox1.SuspendLayout();
            SuspendLayout();
            // 
            // groupRtc
            // 
            groupRtc.Controls.Add(btnSendCurrentTime);
            groupRtc.Controls.Add(btnSetRtc);
            groupRtc.Controls.Add(dtpRtc);
            groupRtc.Location = new Point(13, 214);
            groupRtc.Margin = new Padding(4);
            groupRtc.Name = "groupRtc";
            groupRtc.Padding = new Padding(4);
            groupRtc.Size = new Size(325, 100);
            groupRtc.TabIndex = 0;
            groupRtc.TabStop = false;
            groupRtc.Text = "RTC时间设置";
            // 
            // btnSendCurrentTime
            // 
            btnSendCurrentTime.Location = new Point(109, 55);
            btnSendCurrentTime.Margin = new Padding(4);
            btnSendCurrentTime.Name = "btnSendCurrentTime";
            btnSendCurrentTime.Size = new Size(93, 23);
            btnSendCurrentTime.TabIndex = 2;
            btnSendCurrentTime.Text = "发送当前时间";
            toolTip.SetToolTip(btnSendCurrentTime, "命令：rtc 当前时间戳");
            btnSendCurrentTime.UseVisualStyleBackColor = true;
            // 
            // btnSetRtc
            // 
            btnSetRtc.Location = new Point(8, 55);
            btnSetRtc.Margin = new Padding(4);
            btnSetRtc.Name = "btnSetRtc";
            btnSetRtc.Size = new Size(93, 23);
            btnSetRtc.TabIndex = 1;
            btnSetRtc.Text = "设置选择时间";
            toolTip.SetToolTip(btnSetRtc, "命令：rtc 时间框的时间戳");
            btnSetRtc.UseVisualStyleBackColor = true;
            // 
            // dtpRtc
            // 
            dtpRtc.CustomFormat = "yyyy-MM-dd HH:mm:ss";
            dtpRtc.Format = DateTimePickerFormat.Custom;
            dtpRtc.Location = new Point(8, 24);
            dtpRtc.Margin = new Padding(4);
            dtpRtc.Name = "dtpRtc";
            dtpRtc.Size = new Size(307, 23);
            dtpRtc.TabIndex = 0;
            // 
            // groupBeep
            // 
            groupBeep.Controls.Add(txtBeepCount);
            groupBeep.Controls.Add(label3);
            groupBeep.Controls.Add(txtOffTime);
            groupBeep.Controls.Add(label2);
            groupBeep.Controls.Add(txtOnTime);
            groupBeep.Controls.Add(label1);
            groupBeep.Controls.Add(btnBeepOff);
            groupBeep.Controls.Add(btnBeepOn);
            groupBeep.Location = new Point(13, 322);
            groupBeep.Margin = new Padding(4);
            groupBeep.Name = "groupBeep";
            groupBeep.Padding = new Padding(4);
            groupBeep.Size = new Size(325, 94);
            groupBeep.TabIndex = 1;
            groupBeep.TabStop = false;
            groupBeep.Text = "蜂鸣器控制";
            // 
            // txtBeepCount
            // 
            txtBeepCount.Location = new Point(262, 27);
            txtBeepCount.Margin = new Padding(4);
            txtBeepCount.Name = "txtBeepCount";
            txtBeepCount.Size = new Size(46, 23);
            txtBeepCount.TabIndex = 7;
            txtBeepCount.Text = "3";
            // 
            // label3
            // 
            label3.AutoSize = true;
            label3.Location = new Point(222, 30);
            label3.Margin = new Padding(4, 0, 4, 0);
            label3.Name = "label3";
            label3.Size = new Size(32, 17);
            label3.TabIndex = 6;
            label3.Text = "次数";
            // 
            // txtOffTime
            // 
            txtOffTime.Location = new Point(168, 27);
            txtOffTime.Margin = new Padding(4);
            txtOffTime.Name = "txtOffTime";
            txtOffTime.Size = new Size(46, 23);
            txtOffTime.TabIndex = 5;
            txtOffTime.Text = "200";
            // 
            // label2
            // 
            label2.AutoSize = true;
            label2.Location = new Point(115, 30);
            label2.Margin = new Padding(4, 0, 4, 0);
            label2.Name = "label2";
            label2.Size = new Size(45, 17);
            label2.TabIndex = 4;
            label2.Text = "关(ms)";
            // 
            // txtOnTime
            // 
            txtOnTime.Location = new Point(61, 27);
            txtOnTime.Margin = new Padding(4);
            txtOnTime.Name = "txtOnTime";
            txtOnTime.Size = new Size(46, 23);
            txtOnTime.TabIndex = 3;
            txtOnTime.Text = "200";
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.Location = new Point(8, 30);
            label1.Margin = new Padding(4, 0, 4, 0);
            label1.Name = "label1";
            label1.Size = new Size(45, 17);
            label1.TabIndex = 2;
            label1.Text = "开(ms)";
            // 
            // btnBeepOff
            // 
            btnBeepOff.Location = new Point(86, 63);
            btnBeepOff.Margin = new Padding(4);
            btnBeepOff.Name = "btnBeepOff";
            btnBeepOff.Size = new Size(70, 23);
            btnBeepOff.TabIndex = 1;
            btnBeepOff.Text = "关闭";
            toolTip.SetToolTip(btnBeepOff, "命令：beep off");
            btnBeepOff.UseVisualStyleBackColor = true;
            // 
            // btnBeepOn
            // 
            btnBeepOn.Location = new Point(8, 63);
            btnBeepOn.Margin = new Padding(4);
            btnBeepOn.Name = "btnBeepOn";
            btnBeepOn.Size = new Size(70, 23);
            btnBeepOn.TabIndex = 0;
            btnBeepOn.Text = "开启";
            toolTip.SetToolTip(btnBeepOn, "命令：beep 开启时间 关闭时间 重复次数");
            btnBeepOn.UseVisualStyleBackColor = true;
            // 
            // groupKeys
            // 
            groupKeys.Controls.Add(btnDown);
            groupKeys.Controls.Add(btnUp);
            groupKeys.Controls.Add(btnMode);
            groupKeys.Controls.Add(btnEnter);
            groupKeys.Location = new Point(13, 147);
            groupKeys.Margin = new Padding(4);
            groupKeys.Name = "groupKeys";
            groupKeys.Padding = new Padding(4);
            groupKeys.Size = new Size(325, 59);
            groupKeys.TabIndex = 2;
            groupKeys.TabStop = false;
            groupKeys.Text = "按键控制 (Shift+点击=长按)";
            // 
            // btnDown
            // 
            btnDown.Location = new Point(263, 24);
            btnDown.Margin = new Padding(4);
            btnDown.Name = "btnDown";
            btnDown.Size = new Size(53, 23);
            btnDown.TabIndex = 3;
            btnDown.Tag = "DOWN";
            btnDown.Text = "向下";
            toolTip.SetToolTip(btnDown, "命令：key down");
            btnDown.UseVisualStyleBackColor = true;
            // 
            // btnUp
            // 
            btnUp.Location = new Point(178, 24);
            btnUp.Margin = new Padding(4);
            btnUp.Name = "btnUp";
            btnUp.Size = new Size(53, 23);
            btnUp.TabIndex = 2;
            btnUp.Tag = "UP";
            btnUp.Text = "向上";
            toolTip.SetToolTip(btnUp, "命令：key up");
            btnUp.UseVisualStyleBackColor = true;
            // 
            // btnMode
            // 
            btnMode.Location = new Point(93, 24);
            btnMode.Margin = new Padding(4);
            btnMode.Name = "btnMode";
            btnMode.Size = new Size(53, 23);
            btnMode.TabIndex = 1;
            btnMode.Tag = "EXIT";
            btnMode.Text = "模式";
            toolTip.SetToolTip(btnMode, "命令：key exit");
            btnMode.UseVisualStyleBackColor = true;
            // 
            // btnEnter
            // 
            btnEnter.Location = new Point(8, 24);
            btnEnter.Margin = new Padding(4);
            btnEnter.Name = "btnEnter";
            btnEnter.Size = new Size(53, 23);
            btnEnter.TabIndex = 0;
            btnEnter.Tag = "ENTER";
            btnEnter.Text = "进入";
            toolTip.SetToolTip(btnEnter, "命令：key enter");
            btnEnter.UseVisualStyleBackColor = true;
            // 
            // label4
            // 
            label4.AutoSize = true;
            label4.Location = new Point(8, 25);
            label4.Margin = new Padding(4, 0, 4, 0);
            label4.Name = "label4";
            label4.Size = new Size(56, 17);
            label4.TabIndex = 1;
            label4.Text = "串口选择";
            // 
            // btnOpenPort
            // 
            btnOpenPort.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
            btnOpenPort.Location = new Point(9, 88);
            btnOpenPort.Margin = new Padding(4);
            btnOpenPort.Name = "btnOpenPort";
            btnOpenPort.Size = new Size(306, 25);
            btnOpenPort.TabIndex = 0;
            btnOpenPort.Text = "打开串口";
            btnOpenPort.UseVisualStyleBackColor = true;
            // 
            // label5
            // 
            label5.AutoSize = true;
            label5.BackColor = Color.Transparent;
            label5.Location = new Point(9, 58);
            label5.Margin = new Padding(4, 0, 4, 0);
            label5.Name = "label5";
            label5.Size = new Size(44, 17);
            label5.TabIndex = 3;
            label5.Text = "波特率";
            // 
            // cmbBaudRate
            // 
            cmbBaudRate.Anchor = AnchorStyles.Top | AnchorStyles.Right;
            cmbBaudRate.DropDownStyle = ComboBoxStyle.DropDownList;
            cmbBaudRate.FormattingEnabled = true;
            cmbBaudRate.Location = new Point(74, 55);
            cmbBaudRate.Margin = new Padding(4);
            cmbBaudRate.Name = "cmbBaudRate";
            cmbBaudRate.Size = new Size(241, 25);
            cmbBaudRate.TabIndex = 4;
            // 
            // cmbPort
            // 
            cmbPort.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
            cmbPort.DropDownStyle = ComboBoxStyle.DropDownList;
            cmbPort.FormattingEnabled = true;
            cmbPort.Location = new Point(74, 22);
            cmbPort.Margin = new Padding(4);
            cmbPort.Name = "cmbPort";
            cmbPort.Size = new Size(241, 25);
            cmbPort.TabIndex = 2;
            // 
            // groupBox1
            // 
            groupBox1.Controls.Add(btnOpenPort);
            groupBox1.Controls.Add(label5);
            groupBox1.Controls.Add(cmbBaudRate);
            groupBox1.Controls.Add(label4);
            groupBox1.Controls.Add(cmbPort);
            groupBox1.Location = new Point(13, 12);
            groupBox1.Name = "groupBox1";
            groupBox1.Size = new Size(325, 128);
            groupBox1.TabIndex = 3;
            groupBox1.TabStop = false;
            groupBox1.Text = "串口选择";
            // 
            // MainForm
            // 
            AutoScaleDimensions = new SizeF(7F, 17F);
            AutoScaleMode = AutoScaleMode.Font;
            BackColor = Color.White;
            ClientSize = new Size(351, 433);
            Controls.Add(groupBeep);
            Controls.Add(groupRtc);
            Controls.Add(groupBox1);
            Controls.Add(groupKeys);
            Icon = (Icon)resources.GetObject("$this.Icon");
            Margin = new Padding(4);
            MaximumSize = new Size(367, 472);
            MinimumSize = new Size(367, 472);
            Name = "MainForm";
            Text = "糖糖的串口小工具";
            groupRtc.ResumeLayout(false);
            groupBeep.ResumeLayout(false);
            groupBeep.PerformLayout();
            groupKeys.ResumeLayout(false);
            groupBox1.ResumeLayout(false);
            groupBox1.PerformLayout();
            ResumeLayout(false);
        }

        private ToolTip toolTip;
        private System.ComponentModel.IContainer components;
        private GroupBox groupBox1;
    }
}
