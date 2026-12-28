<?php
$instances_dir = '.';
$instances = [];

if (is_dir($instances_dir))
{
  $scan = scandir($instances_dir);

  foreach ($scan as $folder)
  {
    if ($folder === '.' || $folder === '..' || $folder === 'DaemonDeck')
    {
      continue;
    }

    $path = $instances_dir . '/' . $folder;

    if (is_dir($path))
    {
      $conf_file = $path . '/' . $folder . '.conf';
      $config_data = [];

      if (file_exists($conf_file))
      {
        $lines = file($conf_file, FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES);
        $in_server_block = false;

        foreach ($lines as $line)
        {
          $line = trim($line);

          // Skip blank lines or comment lines
          if ($line === '' || str_starts_with($line, '#') || str_starts_with($line, '//'))
            {
            continue;
              }

              if (preg_match('/^server\s*\{$/', $line)) {
                  $in_server_block = true;
                  continue;
              }

              if ($line === '}') {
                  $in_server_block = false;
                  continue;
              }

              if ($in_server_block) {
                  // Strip trailing semicolon and split into key and value
                  $clean_line = rtrim($line, ';');
                  $parts = preg_split('/\s+/', trim($clean_line), 2);

                  if (count($parts) === 2) {
                      [$key, $val] = $parts;
                      $config_data[trim($key)] = trim($val);
                  }
              }
          }
      }

      $instances[$folder] = [
          'name'       => $config_data['name'] ?? $folder,
          'edition'    => $config_data['edition'] ?? 'unknown',
          'version'    => $config_data['vers'] ?? $config_data['version'] ?? 'Unknown',
          'mod_loader' => $config_data['mod_loader'] ?? 'vanilla',
          'min_ram'    => $config_data['min_ram'] ?? null,
          'max_ram'    => $config_data['max_ram'] ?? null,
          'status'     => $config_data['status'] ?? 'idle',
          'pid'        => $config_data['pid'] ?? null,
      ];
    }
  }
}
?>

<!DOCTYPE html>
<html lang="en">
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>DaemonCraft</title>
    <link rel="stylesheet" href="../css/instances-root.css">
  </head>

  <body>

    <aside>
      <div class="sidebar-brand">DaemonCraft</div>
        <ul class="sidebar-menu">
          <li class="active"><a href="../instances/">Instances</a></li>
          <li><a href="../datastores/">Datastores</a></li>
          <li><a href="../schedule/">Schedule</a></li>
          <li><a href="../config/">Configuration</a></li>
          <li><a href="../file-manager/">File Manager</a></li>
          <li><a href="../logs/">Support & Logs</a></li>
        </ul>
    </aside>

    <main>
      <header>
        <h1>Instances</h1>
      </header>

      <div class="content-body">
        <div class="toolbar">
          <button class="btn">Refresh</button>
          <button class="btn btn-green">Start All</button>
          <button class="btn btn-red">Stop All</button>
          <a href="#createModal" class="btn btn-green" style="margin-left: auto; text-decoration: none; display: inline-flex; align-items: center;">+ Create Instance</a>
        </div>

        <div class="instance-grid">
          <?php if (empty($instances)): ?>
            <p style="color: var(--text-muted); grid-column: 1 / -1;">No instances created yet. Click below to make one!</p>
            <a href="#createModal" class="create-card" style="text-decoration: none;">
              <span>+</span>
              <p>Create New Instance</p>
            </a>
          <?php else: ?>
            <?php foreach ($instances as $name => $info): ?>
              <?php 
                $status_class = ($info['status'] === 'running') ? 'running' : 'idle';
                if ($info['status'] === 'error') $status_class = 'error';
              ?>
              <div class="instance-card <?php echo $status_class; ?>">
                <div class="card-header">
                  <div class="card-title">
                    <h3><?php echo htmlspecialchars($name); ?></h3>
                    <p><?php echo htmlspecialchars($info['edition']); ?> • Version <?php echo htmlspecialchars($info['version']); ?></p>
                  </div>

                  <span class="badge <?php echo $status_class; ?>">
                    <?php echo ucfirst(htmlspecialchars($info['status'])); ?>
                  </span>

                </div>
<!--
                <div class="card-metrics">
                  <div>Status <strong><?php echo $info['pid'] ? "PID {$info['pid']}" : "Stopped"; ?></strong></div>
                </div>
-->
                <div class="card-actions">
                  <button onclick="window.location.href='<?php echo htmlspecialchars($name); ?>'">Manage Instance</button>
                  <?php if ($info['status'] === 'running'): ?>
                    <button style="color: var(--accent-red);">Stop</button>
                  <?php else: ?>
                    <button style="color: var(--accent-green);">Start</button>
                  <?php endif; ?>
                  <form action="../scripts/delete_inst.php" method="POST" style="display:inline;" onsubmit="return confirm('Delete instance &quot;<?php echo htmlspecialchars($name, ENT_QUOTES); ?>&quot; and all its files?');">
                    <input type="hidden" name="instance_name" value="<?php echo htmlspecialchars($name, ENT_QUOTES); ?>">
                    <button type="submit" style="color: var(--accent-red);">Delete</button>
                  </form>
                </div>
              </div>
            <?php endforeach; ?>
          <?php endif; ?>
        </div>
      </div>
    </main>

    <div id="createModal" class="modal-overlay">
      <div class="modal-content">
        <div class="modal-header">
          <h2>Create New Minecraft Instance</h2>
          <a href="#" class="modal-close" style="text-decoration: none; color: var(--text-muted);">&times;</a>
        </div>
            
        <form action="../scripts/create_inst.php" method="POST">
          <div class="form-group">
            <label>Instance Name</label>
            <input type="text" name="instance_name" placeholder="e.g. Main Survival" required>
          </div>

          <div class="form-group">
            <label>Game Edition</label>
            <select name="edition">
              <option value="java">Java Edition</option>
              <option value="bedrock">Bedrock Edition</option>
            </select>
          </div>

          <div class="form-group">
            <label>Version</label>
            <select name="version">
              <option value="26.3">26.3</option>
            </select>
          </div>
<!--
          <div class="form-group">
            <label>Port Number</label>
            <input type="number" name="port" value="25565" required>
          </div>
-->
<!--
          <div class="form-group version-java">
            <label>Version</label>
            <select name="version">
              <option value="26.3">26.3</option>
            </select>
          </div>

          <div class="form-group version-bedrock">
            <label>Version</label>
            <select name="version">
              <option value="latest">Latest Release</option>
              <option value="preview>Latest Preview</option>
            </select>
          </div>

          <div class="java-only">
            <div class="form-group">
              <label>Mod Loader</label>
              <select name="mod">
                <option value="vanilla">Vanilla</option>
                <option value="forge">Forge</option>
                <option value="fabric">Fabric</option>
                <option value="neoforge">NeoForge</option>
                <option value="quilt">Quilt</option>
              </select>
            </div>

            <div class="form-group">
              <label>Minimum ram allocation (MB)</label>
              <input type="number" name="min" value="2000">
            </div>

            <div class="form-group">
              <label>Maximum ram allocation (MB)</label>
              <input type="number" name="max" value="4000">
            </div>

            <div class="form-group">
              <label>Start After Creation</label>
              <select name="start">
                <option value="y">Yes</option>
                <option value="n">No</option>
              </select>
            </div>
          </div>
-->

          <div class="form-group">
            <label>Mod Loader</label>
            <select name="mod">
              <option value="vanilla">Vanilla</option>
              <option value="forge">Forge</option>
              <option value="fabric">Fabric</option>
              <option value="neoforge">NeoForge</option>
              <option value="quilt">Quilt</option>
            </select>
          </div>

          <div class="form-group">
            <label>Minimum ram allocation (MB)</label>
            <input type="number" name="min" value="2000">
          </div>

          <div class="form-group">
            <label>Maximum ram allocation (MB)</label>
            <input type="number" name="max" value="4000">
          </div>

          <div class="form-group">
            <label>Start After Creation</label>
            <select name="start">
              <option value="y">Yes</option>
              <option value="n">No</option>
            </select>
          </div>

          <div class="modal-footer">
            <a href="#" class="btn" style="text-decoration: none; display: inline-block; line-height: normal; padding-top: 10px;">Cancel</a>
            <button type="submit" class="btn btn-green">Create Instance</button>
          </div>
        </form>
      </div>
    </div>
  </body>
</html>