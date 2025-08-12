Add-Type -AssemblyName System.Windows.Forms
$form = New-Object System.Windows.Forms.Form
$form.Text = "select size"
$form.Size = New-Object System.Drawing.Size(250, 300)
$form.StartPosition = 'CenterScreen'
$FormComboBox = New-Object System.Windows.Forms.ListBox
$sizes = @(
    @(16, 16),
    @(128, 128),
    @(256, 256),
    @(300, 150),
    @(500, 250),
    @(1000, 500),
    @(2000, 1000),
    @(4000, 2000)
)
foreach ($size in $sizes) { [void]$FormComboBox.Items.Add("$($size[0])x$($size[1])"); }
$FormComboBox.Location = New-Object System.Drawing.Point(60, 90)
$form.Controls.Add($FormComboBox)
$comboBox = New-Object System.Windows.Forms.ComboBox
$comboBox.Location = New-Object System.Drawing.Point(60, 40)
[void]$comboBox.Items.Add("Init: Empty")
[void]$comboBox.Items.Add("Init: Full random")
[void]$comboBox.Items.Add("Init: Center random")
$comboBox.Text = 'Init: Empty'
$form.Controls.Add($comboBox)
$yesButton = New-Object System.Windows.Forms.Button
$yesButton.Location = New-Object System.Drawing.Point(60, 200)
$yesButton.Size = New-Object System.Drawing.Size(75, 23)
$yesButton.Text = 'Create'
$yesButton.DialogResult = [System.Windows.Forms.DialogResult]::Yes
$form.AcceptButton = $yesButton
$form.Controls.Add($yesButton)
$label = New-Object System.Windows.Forms.Label
$label.Location = New-Object System.Drawing.Point(70, 20)
$label.Size = New-Object System.Drawing.Size(280, 60)
$label.Text = 'select one of sizes'
$form.Controls.Add($label)
$form.TopMost = $true
while (!$FormComboBox.selectedItem -or !($res2 -in @("Init: Empty", "Init: Full random", "Init: Center random")))
{
    [void]$form.ShowDialog(); $res1 = $FormComboBox.selectedItem -split 'x'; $res2 = $comboBox.Text
}
if ($res2 -eq "Init: Empty") {$bits = 0;}
if ($res2 -eq "Init: Full random") {$bits = 1;}
if ($res2 -eq "Init: Center random") {$bits = 2;}
exit (($res1[0] -shl 16) -bor ($res1[1] -shl 2)) -bor ($bits)
