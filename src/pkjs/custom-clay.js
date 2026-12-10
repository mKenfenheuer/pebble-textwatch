// Runs inside the Clay settings page. Shows the colour pickers only for the
// "Custom" theme and hides the theme controls while maximum contrast is on.
module.exports = function () {
  var clayConfig = this;

  clayConfig.on(clayConfig.EVENTS.AFTER_BUILD, function () {
    var theme = clayConfig.getItemByMessageKey('THEME');
    var contrast = clayConfig.getItemByMessageKey('HIGH_CONTRAST');
    var pickers = ['CUSTOM_BG', 'CUSTOM_FG', 'CUSTOM_ACCENT'].map(function (key) {
      return clayConfig.getItemByMessageKey(key);
    });

    function update() {
      var highContrast = contrast.get();
      var custom = theme.get() === '8';
      if (highContrast) { theme.hide(); } else { theme.show(); }
      pickers.forEach(function (picker) {
        if (custom && !highContrast) { picker.show(); } else { picker.hide(); }
      });
    }

    theme.on('change', update);
    contrast.on('change', update);
    update();
  });
};
