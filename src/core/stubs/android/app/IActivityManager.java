package android.app;
public interface IActivityManager extends android.os.IInterface {
    void killApplicationProcess(String ad, int uid) throws android.os.RemoteException;
    abstract class Stub extends android.os.Binder implements IActivityManager { public static IActivityManager asInterface(android.os.IBinder b) { throw new RuntimeException(); } }
}
