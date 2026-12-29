package android.view;
public interface IWindowManager extends android.os.IInterface {
    void refreshScreenCaptureDisabled() throws android.os.RemoteException;
    abstract class Stub extends android.os.Binder implements IWindowManager { public static IWindowManager asInterface(android.os.IBinder b) { throw new RuntimeException(); } }
}
