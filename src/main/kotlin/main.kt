import java.awt.BorderLayout
import java.awt.Dimension
import javax.swing.JButton
import javax.swing.JFrame
import javax.swing.SwingUtilities


fun main() {
    val frame = JFrame("AWT test")
    frame.setDefaultCloseOperation(JFrame.DISPOSE_ON_CLOSE)
    frame.layout = BorderLayout()
    frame.setPreferredSize(Dimension(600, 600))
    val player = MpvPlayer()
    frame.add(player, BorderLayout.CENTER)
    frame.add(JButton("Click me"), BorderLayout.NORTH)
    frame.pack()
    frame.isVisible = true
    frame.transferFocus()
    SwingUtilities.invokeLater{
        player.render()
        player.playFile("D:\\downloads\\test.mkv")
    }
}