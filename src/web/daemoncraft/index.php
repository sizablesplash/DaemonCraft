<?php
  session_start();

  $error = '';

  if ($_SERVER['REQUEST_METHOD'] === 'POST')
  {
  try
  {
    $password = filter_input(INPUT_POST, 'password');

    if (!class_exists('User'))
    {
      class User
      {
        // php -r "echo password_hash('PASSWORD_PLACEHOLDER', PASSWORD_DEFAULT, ['cost' => 15]) . PHP_EOL;"
        public static string $password_hash = '$2y$15$I.pyG.PgNkPgBlsaSmKQp.fzVvEKwIL.5A4PwFB9MdKFRiqaqHOsq'; // Replace with real hash
        public static function save()
        {
          // Save rehashed password if needed
        }
      }
    }

    if (password_verify($password, User::$password_hash) === false)
    {
      throw new Exception('INVALID PASSWORD!');
    }

    $currentHashAlgorithm = PASSWORD_DEFAULT;
    $currentHashOptions = array('cost' => 15);
    $passwordNeedsRehash = password_needs_rehash(
      User::$password_hash,
      $currentHashAlgorithm,
      $currentHashOptions
    );

    if ($passwordNeedsRehash === true)
    {
      User::$password_hash = password_hash(
        $password,
        $currentHashAlgorithm,
        $currentHashOptions
      );
      User::save();
    }

    $_SESSION['user_logged_in'] = 'yes';

    header('Location: instances/');
    exit;
    }
    catch (Exception $e)
    {
      http_response_code(401);
      $error = $e->getMessage();
    }
    //
  }
?>

<!DOCTYPE html>
<html lang="en">
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>DaemonCraft Login</title>
    <link rel="stylesheet" href="css/login.css">
  </head>
  <body>
    <div class="main-content">
      <h1>DaemonCraft</h1>
      <p class="subtitle">Locate the config file to view login info</p>

      <form action="" method="POST">
        <div class="form-group">
          <label for="password">Password</label>
          <input type="password" id="password" name="password" required>
        </div>

        <button type="submit" class="btn-login">Log In</button>
      </form>
    </div>
  </body>
</html>