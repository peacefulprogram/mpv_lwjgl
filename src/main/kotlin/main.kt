import java.awt.BorderLayout
import java.awt.Canvas
import java.awt.Dimension
import javax.swing.JButton
import javax.swing.JFrame
import javax.swing.SwingUtilities

fun main() {
    System.loadLibrary("liblwjgl_mpv")
    val frame = JFrame("AWT test")
    frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE)
    frame.layout = BorderLayout()
    frame.setPreferredSize(Dimension(600, 600))
//    val player = MpvPlayer()
//    frame.add(player, BorderLayout.CENTER)
    val player = WidPlayer()
    val canvas = Canvas()
    frame.add(canvas, BorderLayout.CENTER)
    frame.add(JButton("Click me"), BorderLayout.NORTH)
    frame.pack()
    frame.isVisible = true
    frame.transferFocus()
    player.attach(canvas)
    player.open("D:\\downloads\\test.mkv")
//    SwingUtilities.invokeLater{
//        player.render()
//        player.playFile("D:\\downloads\\test.mkv")
//    }
}